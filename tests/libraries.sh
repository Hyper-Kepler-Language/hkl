#!/bin/sh
# Builds libraries with hklc and uses them, the way programs of other languages and
# of hkl do. test.sh runs it after the cases; it can run alone too:
#
#   sh tests/libraries.sh [build/hklc]
#
# - `mathlib` (tests/libraries/mathlib), a dynamic library, and the same source as a
#   static one: a C program calls both through the header hklc writes.
# - `first` and `second`, two static libraries with the same names inside, in one
#   C program: they do not clash.
# - an hkl program that loads `mathlib` and a library written in C with `std::library`.
# - an hkl program linked with `first` and `mathlib` through `[link]` in hkl.toml.
# - `mathlib` and the two hkl programs again, built with `--release`.
#
# What each program prints is compared with the `.expect` file of the same name.
# Everything is built into build/libraries.

root=$(cd "$(dirname "$0")/.." && pwd)
cd "$root"
suffix=""
system=other
case "$(uname -s)" in
    MINGW* | MSYS* | CYGWIN*) suffix=".exe"; system=windows ;;
    Darwin) system=macos ;;
esac
hklc="${1:-build/hklc$suffix}"
cc="${HKL_CC:-clang}"
here="tests/libraries"
out="build/libraries"
static="$out/static"

# The names of the files of a library on this system.
if [ $system = windows ]; then
    dynamic_file() { echo "$1.dll"; }
    static_file() { echo "$1.lib"; }
    link_dynamic() { echo "$out/$1.lib"; }
    system_libraries=""
elif [ $system = macos ]; then
    dynamic_file() { echo "lib$1.dylib"; }
    static_file() { echo "lib$1.a"; }
    link_dynamic() { echo "-L$out -l$1 -Wl,-rpath,$root/$out"; }
    system_libraries="-lm -pthread -ldl"
else
    dynamic_file() { echo "lib$1.so"; }
    static_file() { echo "lib$1.a"; }
    link_dynamic() { echo "-L$out -l$1 -Wl,-rpath,$root/$out"; }
    system_libraries="-lm -pthread -ldl"
fi
c_shared="-shared"
[ $system = windows ] || c_shared="-shared -fPIC"

failed=0
step() {
    what="$1"
    shift
    if ! "$@"; then
        echo "FAILED libraries: $what"
        failed=$((failed + 1))
        return 1
    fi
}

# Runs a program and compares what it prints with `name.expect`.
check_output() {
    name="$1"
    label="$2"
    shift 2
    actual=$(HKL_LEAK_CHECK=1 LD_LIBRARY_PATH="$root/$out" DYLD_LIBRARY_PATH="$root/$out" PATH="$root/$out:$PATH" "$@" 2>/dev/null)
    code=$?
    expected=$(tr -d '\r' < "$here/$name.expect")
    if [ $code -ne 0 ] || [ "$actual" != "$expected" ]; then
        echo "FAILED libraries: $label ended with exit code $code and printed:"
        echo "$actual"
        failed=$((failed + 1))
    else
        echo "ok libraries: $label"
    fi
}

rm -rf "$out"
mkdir -p "$out" "$static/mathlib"

# The libraries.
built=1
step "mathlib, dynamic" "$hklc" build "$here/mathlib/lib.hkl" -o "$out/$(dynamic_file mathlib)" --header || built=0
cp "$here/mathlib/lib.hkl" "$static/mathlib/lib.hkl"
printf '[package]\nname = "mathlib"\nlibrary = "static"\n' > "$static/mathlib/hkl.toml"
step "mathlib, static" "$hklc" build "$static/mathlib/lib.hkl" -o "$static/$(static_file mathlib)" --header || built=0
for name in first second; do
    step "$name, static" "$hklc" build "$here/$name/lib.hkl" -o "$out/$(static_file $name)" --header || built=0
done
# shellcheck disable=SC2086
step "c_counter, written in C" $cc -w $c_shared "$here/c_counter.c" -o "$out/$(dynamic_file c_counter)" || built=0
[ $built = 1 ] || exit 1

# C programs.
# shellcheck disable=SC2046,SC2086
if step "use_mathlib.c with the dynamic library" $cc -w "$here/use_mathlib.c" -I"$out" $(link_dynamic mathlib) -o "$out/use_mathlib$suffix"; then
    check_output use_mathlib "use_mathlib.c with the dynamic library" "$out/use_mathlib$suffix"
fi
# shellcheck disable=SC2086
if step "use_mathlib.c with the static library" $cc -w "$here/use_mathlib.c" -I"$static" "$static/$(static_file mathlib)" $system_libraries -o "$out/use_mathlib_static$suffix"; then
    check_output use_mathlib "use_mathlib.c with the static library" "$out/use_mathlib_static$suffix"
fi
# shellcheck disable=SC2086
if step "two_static.c" $cc -w "$here/two_static.c" -I"$out" "$out/$(static_file first)" "$out/$(static_file second)" $system_libraries -o "$out/two_static$suffix"; then
    check_output two_static "two_static.c with first and second" "$out/two_static$suffix"
fi

# hkl programs.
if step "loader" "$hklc" build "$here/loader/main.hkl" -o "$out/loader$suffix"; then
    check_output loader "loader, with std::library" "$out/loader$suffix" "$out/$(dynamic_file mathlib)" "$out/$(dynamic_file c_counter)"
fi
if step "linker" "$hklc" build "$here/linker/main.hkl" -o "$out/linker$suffix"; then
    check_output linker "linker, with [link]" "$out/linker$suffix"
fi

# The same with --release: the libraries, and the programs, whose units are compiled
# on their own and optimised together when they are linked.
release="$out/release"
mkdir -p "$release/static"
if [ $system = windows ]; then
    release_dynamic="$release/mathlib.lib"
else
    release_dynamic="-L$release -lmathlib -Wl,-rpath,$root/$release"
fi
if step "mathlib, dynamic, --release" "$hklc" build "$here/mathlib/lib.hkl" --release -o "$release/$(dynamic_file mathlib)" --header &&
    # shellcheck disable=SC2086
    step "use_mathlib.c with the dynamic library built with --release" $cc -w "$here/use_mathlib.c" -I"$release" $release_dynamic -o "$release/use_mathlib$suffix"; then
    check_output use_mathlib "use_mathlib.c with the dynamic library built with --release" "$release/use_mathlib$suffix"
fi
if step "mathlib, static, --release" "$hklc" build "$static/mathlib/lib.hkl" --release -o "$release/static/$(static_file mathlib)" --header &&
    # shellcheck disable=SC2086
    step "use_mathlib.c with the static library built with --release" $cc -w "$here/use_mathlib.c" -I"$release/static" "$release/static/$(static_file mathlib)" $system_libraries -o "$release/static/use_mathlib$suffix"; then
    check_output use_mathlib "use_mathlib.c with the static library built with --release" "$release/static/use_mathlib$suffix"
fi
if step "loader, --release" "$hklc" build "$here/loader/main.hkl" --release -o "$out/loader-release$suffix"; then
    check_output loader "loader, with std::library, built with --release" "$out/loader-release$suffix" "$out/$(dynamic_file mathlib)" "$out/$(dynamic_file c_counter)"
fi
if step "linker, --release" "$hklc" build "$here/linker/main.hkl" --release -o "$out/linker-release$suffix"; then
    check_output linker "linker, with [link], built with --release" "$out/linker-release$suffix"
fi

[ $failed -eq 0 ]
