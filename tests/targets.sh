#!/bin/sh
# The files of a module for one target, chosen with `--target`. test.sh runs it after
# bind; it can run alone too:
#
#   sh tests/targets.sh [build/hklc]
#
# tests/targets/app depends on tests/targets/zlibish, whose `raw` has a file for
# windows-x64, linux-x64 and macos, and one for windows-arm64 with a mistake in it.
# Nothing is run, so every target can be asked for on every machine:
# - `ir --target` takes raw.linux-x64.hkl, raw.windows-x64.hkl, and raw.macos.hkl for
#   both processors of macOS;
# - for linux-arm64, and for `--target linux`, which names no processor, no file fits:
#   an error that names the module, the target and the files there are;
# - with one cache, a check for linux-x64 is fine, one for windows-arm64 finds the
#   mistake in its file, and the next for linux-x64 is fine again;
# - `doc --target` writes the page of `raw` from the file for that target.
#
# Everything is written into build/targets.

root=$(cd "$(dirname "$0")/.." && pwd)
cd "$root"
suffix=""
case "$(uname -s)" in MINGW* | MSYS* | CYGWIN*) suffix=".exe" ;; esac
hklc="${1:-build/hklc$suffix}"
out="build/targets"
app="tests/targets/app/main.hkl"
failed=0

rm -rf "$out"
mkdir -p "$out"

report() {
    if [ "$2" = yes ]; then
        echo "ok targets: $1"
    else
        echo "FAILED targets: $1"
        [ -n "$3" ] && echo "$3"
        failed=$((failed + 1))
    fi
}

# Whether a text starts with another.
starts() {
    case "$1" in
        "$2"*) return 0 ;;
    esac
    return 1
}

for pair in x86_64-linux-gnu:linux-x64 x86_64-windows-msvc:windows-x64 aarch64-apple-macos:macos x86_64-apple-macos:macos; do
    triple=${pair%%:*}
    file=${pair#*:}
    said=$("$hklc" ir --target "$triple" "$app" 2>&1) && fine=yes || fine=no
    case "$said" in
        *"c\"raw for $file\\00\""*) ;;
        *) fine=no ;;
    esac
    report "--target $triple takes raw.$file.hkl" $fine
done

said=$("$hklc" check --target aarch64-linux-gnu "$app" 2>&1 | tr -d '\r')
wanted='../zlibish/lib.hkl:3:1: error: the module `raw` of the package `zlibish` has no file for linux-arm64: there are `raw.linux-x64.hkl`, `raw.macos.hkl`, `raw.windows-arm64.hkl` and `raw.windows-x64.hkl`; `hklc bind --target aarch64-linux-gnu` makes one'
"$hklc" check --target aarch64-linux-gnu "$app" > /dev/null 2>&1
[ $? -eq 1 ] && starts "$said" "$wanted" && fine=yes || fine=no
report 'no file for linux-arm64 is an error' $fine "$said"

said=$("$hklc" check --target linux "$app" 2>&1 | tr -d '\r')
wanted='../zlibish/lib.hkl:3:1: error: the module `raw` of the package `zlibish` has no file for linux: there are `raw.linux-x64.hkl`, `raw.macos.hkl`, `raw.windows-arm64.hkl` and `raw.windows-x64.hkl`; add `raw.linux.hkl` or `raw.hkl`'
"$hklc" check --target linux "$app" > /dev/null 2>&1
[ $? -eq 1 ] && starts "$said" "$wanted" && fine=yes || fine=no
report '--target linux names no processor: raw.linux-x64.hkl does not fit' $fine "$said"

cache="$root/$out/cache"
said=$(HKL_CACHE="$cache" "$hklc" check --target x86_64-linux-gnu "$app" 2>&1) && fine=yes || fine=no
report 'a file for another target is not checked' $fine "$said"
said=$(HKL_CACHE="$cache" "$hklc" check --target aarch64-windows-msvc "$app" 2>&1 | tr -d '\r')
HKL_CACHE="$cache" "$hklc" check --target aarch64-windows-msvc "$app" > /dev/null 2>&1
code=$?
mistake='../zlibish/raw.windows-arm64.hkl:5:12: error: expected `str`, found `whole number`'
[ $code -eq 1 ] && starts "$said" "$mistake" && fine=yes || fine=no
report 'with the same cache, the file for windows-arm64 is checked for it' $fine "$said"
said=$(HKL_CACHE="$cache" "$hklc" check --target x86_64-linux-gnu "$app" 2>&1) && fine=yes || fine=no
report 'and the check for linux-x64 is fine again' $fine "$said"

docs="$out/doc"
said=$("$hklc" doc tests/targets/zlibish -o "$docs" --target x86_64-linux-gnu 2>&1) && fine=yes || fine=no
grep -qF -- '- [raw](raw.md): The raw layer of `zlibish` for linux-x64.' "$docs/index.md" 2>/dev/null || fine=no
[ "$(ls "$docs" 2>/dev/null | tr '\n' ' ')" = "index.md lib.md raw.md " ] || fine=no
report 'doc --target writes the page of raw from raw.linux-x64.hkl' $fine "$said"

[ $failed -eq 0 ]
