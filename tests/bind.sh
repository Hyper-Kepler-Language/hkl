#!/bin/sh
# Makes a package of hkl from a C header with `hklc bind` and uses it. test.sh runs
# it after the libraries; it can run alone too:
#
#   sh tests/bind.sh [build/hklc]
#
# - binds tests/bind/mapping/mapping.h, which has one of every kind of declaration,
#   with `--check`: every struct is laid out by hkl as C lays it out.
# - compares raw.hkl, from its types on, with raw-<system>.expect, where there is one
#   for this system.
# - builds tests/bind/mapping/app, which calls the functions of mapping.c through the
#   package, and compares what it prints with app.expect.
# - binds again over a lib.hkl of its own: lib.hkl stays as it is, raw.hkl is made
#   anew and is the same (but for its head, which has the command line).
# - binds for another target with `--target`: raw.linux-x64.hkl on Windows and
#   raw.windows-x64.hkl elsewhere, the same as raw-<that system>.expect, beside raw.hkl,
#   and taken for that target only.
# - a header that is not there, and a name that cannot be a package, are refused.
#
# Everything is written into build/bind.

root=$(cd "$(dirname "$0")/.." && pwd)
cd "$root"
suffix=""
system=linux
case "$(uname -s)" in
    MINGW* | MSYS* | CYGWIN*) suffix=".exe"; system=windows ;;
    Darwin) system=macos ;;
esac
hklc="${1:-build/hklc$suffix}"
here="tests/bind"
out="build/bind"
package="$out/mapping"
failed=0

rm -rf "$out"
mkdir -p "$out"

report() {
    if [ "$2" = yes ]; then
        echo "ok bind: $1"
    else
        echo "FAILED bind: $1"
        [ -n "$3" ] && echo "$3"
        failed=$((failed + 1))
    fi
}

# raw.hkl from its types on: the head says which clang made it, and where.
body() {
    sed -n '/^\/\/ ----- types -----$/,$p' "$1"
}

# The enums of a raw file: the alias of each type that constants have, and the
# constants. They are the same for every system (C leaves only their sign to the
# compiler, and bind writes one for all).
enums() {
    for name in $(sed -n 's/^public const \([A-Z][A-Za-z0-9_]*\) .*/\1/p' "$1" | sort -u); do
        grep "^public type $name = " "$1"
    done
    grep '^public const [A-Z]' "$1"
}

said=$("$hklc" bind tests/bind/mapping/mapping.h -o "$package" --check 2>&1) && fine=yes || fine=no
report 'mapping.h, with --check' $fine "$said"
[ -f "$package/raw.hkl" ] || exit 1

expected="$here/mapping/raw-$system.expect"
if [ -f "$expected" ]; then
    body "$package/raw.hkl" > "$out/raw-$system.actual"
    if cmp -s "$out/raw-$system.actual" "$expected"; then
        report 'raw.hkl is as expected' yes
    else
        report 'raw.hkl is as expected' no "  what was made is in $out/raw-$system.actual"
    fi
fi

program="$out/app$suffix"
said=$("$hklc" build tests/bind/mapping/app/main.hkl -o "$program" 2>&1) && built=yes || built=no
report 'app builds with the package' $built "$said"
if [ $built = yes ]; then
    HKL_LEAK_CHECK=1 "$program" > "$out/app.txt" 2>/dev/null
    code=$?
    actual=$(tr -d '\r' < "$out/app.txt")
    wanted=$(tr -d '\r' < "$here/mapping/app.expect")
    if [ $code -eq 0 ] && [ "$actual" = "$wanted" ]; then
        report 'app calls mapping.c' yes
    else
        report 'app calls mapping.c' no "$actual"
    fi
fi

# A lib.hkl of its own is kept; raw.hkl is made the same again.
lib="$package/lib.hkl"
printf '// The safe layer, written by hand.\n\nimport raw;\n\npublic int32 doubled(copy int32 x) {\n    return unsafe { camelCase(copy x); };\n}\n' > "$out/mine.hkl"
cp "$out/mine.hkl" "$lib"
body "$package/raw.hkl" > "$out/before.txt"
said=$("$hklc" bind tests/bind/mapping/mapping.h -o "$package" 2>&1) && again=yes || again=no
body "$package/raw.hkl" > "$out/after.txt"
if [ $again = yes ] && cmp -s "$lib" "$out/mine.hkl" && cmp -s "$out/before.txt" "$out/after.txt"; then
    report 'binding again keeps lib.hkl and makes the same raw.hkl' yes
else
    report 'binding again keeps lib.hkl and makes the same raw.hkl' no "$said"
fi
said=$("$hklc" check "$lib" 2>&1) && fine=yes || fine=no
report 'the lib.hkl of its own is accepted' $fine "$said"

# For another target: its file of `raw` beside raw.hkl, made as on that system, which
# `import raw;` takes when the package is built for it.
if [ $system = windows ]; then
    other=linux; triple=x86_64-linux-gnu
else
    other=windows; triple=x86_64-windows-msvc
fi
file="raw.$other-x64.hkl"
body "$package/raw.hkl" > "$out/before.txt"
said=$("$hklc" bind tests/bind/mapping/mapping.h --target $triple -o "$package" 2>&1) && made=yes || made=no
[ -f "$package/$file" ] || made=no
report "with --target, bind writes $file" $made "$said"
if [ $made = yes ]; then
    body "$package/$file" > "$out/raw-$other.actual"
    body "$package/raw.hkl" > "$out/after.txt"
    # The clang of Nix (NIX_CC) reads the headers of its C library for every target,
    # so what it makes for another system is not that system's: there only that the
    # file is made, and that raw.hkl and lib.hkl stay, is checked.
    same=yes
    if [ -z "${NIX_CC:-}" ]; then
        cmp -s "$out/raw-$other.actual" "$here/mapping/raw-$other.expect" || same=no
    fi
    if [ $same = yes ] && cmp -s "$lib" "$out/mine.hkl" && cmp -s "$out/before.txt" "$out/after.txt" && tr '\n' ' ' < "$package/$file" | sed 's|  *// *| |g' | grep -q "So it is $file"; then
        report "$file is as on that system, and raw.hkl and lib.hkl stay" yes
    else
        report "$file is as on that system, and raw.hkl and lib.hkl stay" no "  what was made is in $out/raw-$other.actual"
    fi
    enums "$package/raw.hkl" > "$out/enums-$system.txt"
    enums "$package/$file" > "$out/enums-$other.txt"
    if [ -s "$out/enums-$system.txt" ] && cmp -s "$out/enums-$system.txt" "$out/enums-$other.txt"; then
        report "the enums of raw.hkl and $file are the same" yes
    else
        report "the enums of raw.hkl and $file are the same" no "  see $out/enums-$system.txt and $out/enums-$other.txt"
    fi
    said=$("$hklc" linked --target $triple "$lib" 2>&1)
    if echo "$said" | grep -q "^file [0-9]* $file " && ! echo "$said" | grep -q "^file [0-9]* raw.hkl "; then
        report "built for $other-x64, the package takes $file" yes
    else
        report "built for $other-x64, the package takes $file" no
    fi
    said=$("$hklc" check --target $triple "$lib" 2>&1) && fine=yes || fine=no
    report "the package is accepted for $other-x64" $fine "$said"
    said=$("$hklc" linked "$lib" 2>&1)
    echo "$said" | grep -q "^file [0-9]* raw.hkl " && fine=yes || fine=no
    report 'built for this machine, it still takes raw.hkl' $fine
fi

# `--check` with a `--target` that names this machine checks, and writes the file of
# that target; with one for another system it is refused.
case "$(uname -m)" in
    aarch64|arm64) cpu=aarch64; word=arm64 ;;
    *) cpu=x86_64; word=x64 ;;
esac
case $system in
    windows) here_triple=$cpu-pc-windows-msvc; far_triple=x86_64-linux-gnu ;;
    macos) here_triple=$cpu-apple-macos; far_triple=x86_64-linux-gnu ;;
    *) here_triple=$cpu-linux-gnu; far_triple=x86_64-windows-msvc ;;
esac
here_file="raw.$system-$word.hkl"
said=$("$hklc" bind tests/bind/mapping/mapping.h --target $here_triple --check -o "$package" 2>&1) && fine=yes || fine=no
[ -f "$package/$here_file" ] || fine=no
report "--check with --target $here_triple, this machine, checks and writes $here_file" $fine "$said"
"$hklc" bind tests/bind/mapping/mapping.h --target $far_triple --check -o "$package" > "$out/far.txt" 2>&1
code=$?
[ $code = 2 ] && grep -q "names another one" "$out/far.txt" && fine=yes || fine=no
report '--check with --target for another system is refused' $fine "$(cat "$out/far.txt")"

"$hklc" bind tests/bind/no_such_header.h -o "$out/none" > /dev/null 2>&1
[ $? -eq 1 ] && fine=yes || fine=no
report 'a header that is not there is refused' $fine
"$hklc" bind tests/bind/mapping/mapping.h --name Mapping -o "$out/none" > /dev/null 2>&1
[ $? -eq 2 ] && fine=yes || fine=no
report 'a name that cannot be a package is refused' $fine

[ $failed -eq 0 ]
