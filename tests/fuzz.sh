#!/bin/sh
# Fuzzes the borrow checker (tests/fuzz): writes programs that try to get past it,
# and builds and runs with AddressSanitizer every one that `hklc check` accepts.
#
#   sh tests/fuzz.sh                           500 programs, from seed 1
#   sh tests/fuzz.sh --count 5000 --seed 77    other programs, more of them
#   sh tests/fuzz.sh --show 1234               the program of one seed
#   sh tests/fuzz.sh --mutate tests/cases      changed test programs instead
#
# The words are those of tests/fuzz/main.hkl. What it finds goes to build/fuzz; the
# exit code is 1 if it found anything. It builds the compiler first if build/hklc is
# not there (see bootstrap.sh).
set -e

root=$(cd "$(dirname "$0")/.." && pwd)
cd "$root"
suffix=""
case "$(uname -s)" in MINGW* | MSYS* | CYGWIN*) suffix=".exe" ;; esac
hklc="build/hklc$suffix"
[ -f "$hklc" ] || ./bootstrap.sh

"$hklc" build tests/fuzz/main.hkl -o "build/fuzz$suffix"
if [ $# -eq 0 ]; then
    set -- --count 500 --seed 1
fi
"build/fuzz$suffix" "$hklc" "$@"
