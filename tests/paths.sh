# Paths that are not ASCII: a program in a directory whose name is not ASCII, with a
# module beside it and a file it embeds whose name is not ASCII either, built with
# the cache and the temporary files in such directories too. test.sh runs it after
# the cache of checked units; it can run alone too:
#
#   sh tests/paths.sh [build/hklc]
#
# Everything is made in build/paths-tests. The program (tests/paths) says
# "paths: ok" when what it got is what was written.

root=$(cd "$(dirname "$0")/.." && pwd)
hklc=${1:-$root/build/hklc}
case "$hklc" in
    /*) ;;
    *) hklc="$(pwd)/$hklc" ;;
esac
out="$root/build/paths-tests"
failed=0

rm -rf "$out"
project="$out/projekt_ä_日本"
mkdir -p "$project" "$out/temp_ö_日本"
cp "$root/tests/paths/main.hkl" "$root/tests/paths/teile.hkl" "$project/"
cp "$root/tests/paths/groesse.txt" "$project/größe.txt"
export HKL_CACHE="$out/cache_ü_日本"
export TMPDIR="$out/temp_ö_日本"
unset HKL_NO_CACHE

# Runs a step: its name, then the command. It passes if the command ends well and, for
# a step that runs the program, prints "paths: ok".
step() {
    what=$1
    shift
    said=$("$@" 2>&1)
    code=$?
    if [ $code -ne 0 ]; then
        echo "FAILED paths: $what (exit code $code):"
        echo "$said" | tail -n 5
        failed=1
        return
    fi
    case "$what" in
        *runs*)
            if [ "$(echo "$said" | tr -d '\r' | tail -n 1)" != "paths: ok" ]; then
                echo "FAILED paths: $what says:"
                echo "$said" | tail -n 5
                failed=1
                return
            fi
            ;;
    esac
    echo "ok paths: $what"
}

step "check, from the root" "$hklc" check "$project/main.hkl"
step "build, from the root" "$hklc" build "$project/main.hkl" -o "$project/prüfung"
step "the program built there runs" "$project/prüfung"
step "build --debug" "$hklc" build --debug "$project/main.hkl" -o "$project/prüfung-debug"
step "the program built with --debug runs" "$project/prüfung-debug"
step "run, from the directory itself" sh -c "cd \"$project\" && \"$hklc\" run main.hkl"
step "build --release, from the directory itself" sh -c "cd \"$project\" && \"$hklc\" build --release main.hkl -o fertig"
step "the program built with --release runs" "$project/fertig"
step "build, again from the cache" "$hklc" build "$project/main.hkl" -o "$project/prüfung"
step "the program built from the cache runs" "$project/prüfung"
if [ -z "$(ls "$HKL_CACHE" 2>/dev/null | grep '\.o$')" ]; then
    echo "FAILED paths: the cache in $HKL_CACHE holds no compiled units"
    failed=1
else
    echo "ok paths: the cache holds the compiled units"
fi
step "cache lists the cache" "$hklc" cache

exit $failed
