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

"$hklc" bind tests/bind/no_such_header.h -o "$out/none" > /dev/null 2>&1
[ $? -eq 1 ] && fine=yes || fine=no
report 'a header that is not there is refused' $fine
"$hklc" bind tests/bind/mapping/mapping.h --name Mapping -o "$out/none" > /dev/null 2>&1
[ $? -eq 2 ] && fine=yes || fine=no
report 'a name that cannot be a package is refused' $fine

[ $failed -eq 0 ]
