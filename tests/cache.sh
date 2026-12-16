# The cache of checked units: programs of several files that change between checks.
# test.sh runs it after the packages; it can run alone too:
#
#   sh tests/cache.sh [build/hklc]
#
# Every directory in tests/cache is a program in steps: `1`, `2`, ... hold all its
# files as they are at each step, and the first step comes again at the end. At each
# step the program is checked with the cache that the steps before filled, and
# without the cache: both must say the same, and exit as `expect` says. A program
# that is right is also built with HKL_CACHE_VERIFY=1, which checks it anew and with
# the cache three ways and compares the messages and the generated code.
#
# Everything is made in build/cache-tests, with a cache of its own (HKL_CACHE).

root=$(cd "$(dirname "$0")/.." && pwd)
hklc=${1:-$root/build/hklc}
case "$hklc" in
    /*) ;;
    *) hklc="$(pwd)/$hklc" ;;
esac
out="$root/build/cache-tests"
failed=0

rm -rf "$out"
mkdir -p "$out"

for program in "$root"/tests/cache/*/; do
    name=$(basename "$program")
    work="$out/$name"
    mkdir -p "$work"
    cache="$out/$name-cache"
    steps=$(ls "$program" | grep '^[0-9][0-9]*$' | sort -n)
    first=$(echo "$steps" | head -n 1)
    expected=$(cat "$program/expect")
    wrong=""
    i=0
    for step in $steps $first; do
        i=$((i + 1))
        want=$(echo $expected | cut -d ' ' -f $i)
        rm -f "$work"/*.hkl
        cp "$program/$step"/* "$work"/
        cached=$(cd "$work" && HKL_CACHE="$cache" HKL_NO_CACHE= HKL_CACHE_VERIFY= "$hklc" check main.hkl 2>&1)
        cached_code=$?
        anew=$(cd "$work" && HKL_CACHE="$cache" HKL_NO_CACHE=1 HKL_CACHE_VERIFY= "$hklc" check main.hkl 2>&1)
        anew_code=$?
        if [ "$cached_code" != "$anew_code" ] || [ "$cached" != "$anew" ]; then
            wrong="step $step checked with the cache says something else than without it:
$cached
---
$anew"
            break
        fi
        if [ "$cached_code" != "$want" ]; then
            wrong="step $step exits with $cached_code, not $want:
$cached"
            break
        fi
        if [ "$cached_code" = 0 ]; then
            built=$(cd "$work" && HKL_CACHE="$cache" HKL_NO_CACHE= HKL_CACHE_VERIFY=1 "$hklc" build main.hkl -o program 2>&1)
            if [ $? != 0 ]; then
                wrong="step $step does not build with HKL_CACHE_VERIFY=1:
$built"
                break
            fi
        fi
    done
    if [ -n "$wrong" ]; then
        echo "FAILED cache: $name, $wrong"
        failed=$((failed + 1))
    else
        echo "ok cache: $name"
    fi
done

[ $failed -eq 0 ]
