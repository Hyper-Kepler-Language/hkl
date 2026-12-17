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
# tests/targets/when imports `console` under `when windows` and `terminal` under
# `else`, and has a mistake under `when linux`:
# - a check for windows-x64 or macos-arm64 is fine, one for linux-x64 finds it;
# - `check --all-targets` checks for all six targets, puts the target in front of
#   what it reports and fails for linux-x64 and linux-arm64 only; the same again with
#   one cache says the same, and a check for windows-x64 with that cache is fine;
# - `check --all-targets` of tests/targets/app fails for windows-arm64 and
#   linux-arm64, which have no fitting file or a mistake in it;
# - every branch of tests/cases/when_blocks.hkl is fine for every target;
# - tests/targets/cnames declares `write` of C as std does on Windows and not as it
#   does elsewhere: a check for windows-x64 is fine, `check --all-targets` fails for
#   the four targets of Linux and macOS with the message that names both;
# - `--all-targets` is only for `check`, and not with `--target`.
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

# Whether a text has another in it.
has() {
    case "$1" in
        *"$2"*) return 0 ;;
    esac
    return 1
}

when="tests/targets/when/main.hkl"
said=$("$hklc" check --target x86_64-windows-msvc "$when" 2>&1) && fine=yes || fine=no
report 'when: the branches for windows-x64 are fine' $fine "$said"
said=$("$hklc" check --target aarch64-apple-macos "$when" 2>&1) && fine=yes || fine=no
report 'when: the branches for macos-arm64 are fine' $fine "$said"
mistake='tests/targets/when/main.hkl:15:25: error: this value is not a `int`'
said=$("$hklc" check --target x86_64-linux-gnu "$when" 2>&1 | tr -d '\r')
"$hklc" check --target x86_64-linux-gnu "$when" > /dev/null 2>&1
[ $? -eq 1 ] && starts "$said" "$mistake" && fine=yes || fine=no
report 'when: the branch for linux has a mistake' $fine "$said"
cache="$root/$out/cache-when"
all=$(HKL_CACHE="$cache" "$hklc" check --all-targets "$when" 2>&1 | tr -d '\r')
HKL_CACHE="$cache" "$hklc" check --all-targets "$when" > /dev/null 2>&1
code=$?
fine=no
if [ $code -eq 1 ] && has "$all" "for linux-x64: $mistake" && has "$all" "for linux-arm64: $mistake" && has "$all" 'tests/targets/when/main.hkl fails for 2 of the 6 targets: linux-x64 and linux-arm64'; then
    fine=yes
    for ok in windows-x64 windows-arm64 macos-x64 macos-arm64; do
        has "$all" "for $ok: tests/targets/when/main.hkl: ok, 2 declarations" || fine=no
        has "$all" "for $ok: $mistake" && fine=no
    done
fi
report 'when: check --all-targets finds the mistake for linux-x64 and linux-arm64 only' $fine "$all"
again=$(HKL_CACHE="$cache" "$hklc" check --all-targets "$when" 2>&1 | tr -d '\r')
[ "$again" = "$all" ] && fine=yes || fine=no
report 'when: with the same cache it says the same again' $fine "$again"
said=$(HKL_CACHE="$cache" "$hklc" check --target x86_64-windows-msvc "$when" 2>&1) && fine=yes || fine=no
report 'when: and a check for windows-x64 with that cache is fine' $fine "$said"
said=$("$hklc" check --all-targets "$app" 2>&1 | tr -d '\r')
"$hklc" check --all-targets "$app" > /dev/null 2>&1
[ $? -eq 1 ] && has "$said" 'tests/targets/app/main.hkl fails for 2 of the 6 targets: windows-arm64 and linux-arm64' && fine=yes || fine=no
report 'check --all-targets of app fails for windows-arm64 and linux-arm64' $fine "$said"
said=$("$hklc" check --all-targets tests/cases/when_blocks.hkl 2>&1) && fine=yes || fine=no
[ "$(printf '%s\n' "$said" | grep -c ': ok, ')" = 6 ] || fine=no
report 'every branch of tests/cases/when_blocks.hkl is fine for every target' $fine "$said"
cnames="tests/targets/cnames/main.hkl"
said=$("$hklc" check --target x86_64-windows-msvc "$cnames" 2>&1) && fine=yes || fine=no
report 'cnames: `write` declared as on Windows is fine for windows-x64' $fine "$said"
said=$("$hklc" check --all-targets "$cnames" 2>&1 | tr -d '\r')
"$hklc" check --all-targets "$cnames" > /dev/null 2>&1
code=$?
mistake='tests/targets/cnames/main.hkl:6:5: error: the C function `write` is declared twice with other types: here it gives `int32`, in std/builtin.hkl:'
fine=no
if [ $code -eq 1 ] && has "$said" 'tests/targets/cnames/main.hkl fails for 4 of the 6 targets: linux-x64, linux-arm64, macos-x64 and macos-arm64'; then
    fine=yes
    for name in linux-x64 linux-arm64 macos-x64 macos-arm64; do
        has "$said" "for $name: $mistake" || fine=no
    done
fi
report 'cnames: check --all-targets finds the other `write` for Linux and macOS' $fine "$said"
said=$("$hklc" check --all-targets --target x86_64-linux-gnu "$when" 2>&1)
[ $? -eq 2 ] && fine=yes || fine=no
report '--all-targets is not given with --target' $fine "$said"
said=$("$hklc" build --all-targets "$when" 2>&1)
[ $? -eq 2 ] && fine=yes || fine=no
report '--all-targets is only for check' $fine "$said"

docs="$out/doc"
said=$("$hklc" doc tests/targets/zlibish -o "$docs" --target x86_64-linux-gnu 2>&1) && fine=yes || fine=no
grep -qF -- '- [raw](raw.md): The raw layer of `zlibish` for linux-x64.' "$docs/index.md" 2>/dev/null || fine=no
[ "$(ls "$docs" 2>/dev/null | tr '\n' ' ')" = "index.md lib.md raw.md " ] || fine=no
report 'doc --target writes the page of raw from raw.linux-x64.hkl' $fine "$said"

[ $failed -eq 0 ]
