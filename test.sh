#!/bin/sh
# Runs the tests of the compiler.
#
#   ./test.sh                  all cases in tests/cases, the examples, the files of std,
#                              the libraries, bind, the files for one target, the packages
#                              taken with git, the cache of checked units and paths
#                              that are not ASCII
#   ./test.sh --accept         write what the compiler does now to the .expect files
#   ./test.sh switch           only the cases whose name contains "switch"
#   ./test.sh --sanitize address   only the cases, every program built with --sanitize address
#                                  (or thread): a report of the sanitizer fails the case
#
# It builds the compiler first if build/hklc is not there (see bootstrap.sh).
set -e

root=$(cd "$(dirname "$0")" && pwd)
cd "$root"
suffix=""
case "$(uname -s)" in MINGW* | MSYS* | CYGWIN*) suffix=".exe" ;; esac
hklc="build/hklc$suffix"
[ -f "$hklc" ] || ./bootstrap.sh

"$hklc" build tests/runner.hkl -o "build/runner$suffix"
failed=0
"build/runner$suffix" "$hklc" "$@" || failed=1
if [ $# -gt 0 ]; then
    exit $failed
fi

# Every example is a program the compiler accepts.
bad=0
count=0
for example in $(find examples -name "*.hkl" -not -path "*/build/*"); do
    # A file that belongs to a package is checked through the package's main file.
    if [ "$(basename "$example")" != main.hkl ] && [ -f "$(dirname "$example")/hkl.toml" ]; then
        continue
    fi
    count=$((count + 1))
    if ! "$hklc" check "$example" > /dev/null 2>&1; then
        echo "FAILED example $example"
        bad=$((bad + 1))
    fi
done
echo "$((count - bad)) of $count examples are accepted"

# The fuzzer of the borrow checker (tests/fuzz.sh runs it) is a program too.
if ! "$hklc" check tests/fuzz/main.hkl > /dev/null 2>&1; then
    echo "FAILED tests/fuzz/main.hkl is not accepted"
    bad=$((bad + 1))
fi

# Every file of the standard library is accepted, checked as part of it, for every
# target: the branches of `when` for other systems are checked too.
for file in std/*.hkl; do
    if ! "$hklc" check --all-targets "$file" > /dev/null 2>&1; then
        echo "FAILED $file is not accepted for every target"
        bad=$((bad + 1))
    fi
done

# A program that uses what std asks of the system (arguments, environment, files,
# processes) links when it is built with --debug as well: nothing optimizes away the
# functions of other systems there, so each must be declared only under `when` for
# its system.
if ! "$hklc" build --debug tests/cases/system_unicode.hkl -o build/system-debug > build/system-debug.txt 2>&1; then
    echo "FAILED tests/cases/system_unicode.hkl does not build with --debug:"
    tail -5 build/system-debug.txt
    bad=$((bad + 1))
fi

# What `hklc expand` prints of the cases in tests/expand: the program as its
# annotations build it.
for expect in tests/expand/*.expect; do
    name=$(basename "$expect" .expect)
    case_file="tests/cases/$name.hkl"
    if [ ! -f "$case_file" ]; then case_file="tests/cases/$name/main.hkl"; fi
    if ! "$hklc" expand "$case_file" 2> /dev/null | tr -d '\r' | cmp -s - "$expect"; then
        echo "FAILED hklc expand $case_file does not print what $expect says"
        bad=$((bad + 1))
    fi
done

# The text that `hklc expand` prints is a program that does the same. In this case the
# annotations, which are still in the text, change nothing more.
"$hklc" run tests/cases/annotate_one_line.hkl > build/written.txt 2>&1
"$hklc" expand tests/cases/annotate_one_line.hkl > build/expanded.hkl 2> /dev/null
if ! "$hklc" run build/expanded.hkl > build/expanded.txt 2>&1 || ! cmp -s build/written.txt build/expanded.txt; then
    echo "FAILED what hklc expand prints of tests/cases/annotate_one_line.hkl does not do the same:"
    cat build/expanded.txt
    bad=$((bad + 1))
fi

# Libraries built by the compiler, used from C and from hkl (tests/libraries.sh).
libraries=0
sh tests/libraries.sh "$hklc" || libraries=1

# A package made from a C header with `hklc bind` (tests/bind.sh).
bind=0
sh tests/bind.sh "$hklc" || bind=1

# The files of a module for one target, chosen with --target (tests/targets.sh).
targets=0
sh tests/targets.sh "$hklc" || targets=1

# Packages taken with git, from repositories made for the test (tests/packages.sh).
packages=0
sh tests/packages.sh "$hklc" || packages=1

# The cache of checked units, with programs that change between checks (tests/cache.sh).
cache=0
sh tests/cache.sh "$hklc" || cache=1

# A program in a directory whose name is not ASCII, with the cache and the temporary
# files in such directories too (tests/paths.sh).
paths=0
sh tests/paths.sh "$hklc" || paths=1

[ $failed -eq 0 ] && [ $bad -eq 0 ] && [ $libraries -eq 0 ] && [ $bind -eq 0 ] && [ $targets -eq 0 ] && [ $packages -eq 0 ] && [ $cache -eq 0 ] && [ $paths -eq 0 ]
