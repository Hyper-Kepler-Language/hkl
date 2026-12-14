#!/bin/sh
# Builds the hkl compiler from src/.
#
#   ./bootstrap.sh            build/hklc from src/
#
# The compiler is written in hkl, so it takes a compiler to build it: that of the
# release named in the file `stage0` (stage 0). It builds the compiler from src/
# (stage 1), which then builds itself (build/hklc). So src/ uses only what the
# language and the std of that release have; something new is used there once a
# release has it, and `stage0` has moved on to that release.
#
# Stage 0 comes from one of two places:
# - the submodule bootstrap/ (hkl-llvm-bootstrap), when it is checked out: the
#   compiler of the release as LLVM IR, which clang builds. Nothing is downloaded.
#   `git submodule update --init --checkout bootstrap` fetches it.
# - else the archive of the release for this system, downloaded once into
#   build/stage0/ and checked against the SHA-256 in `stage0`.
set -e

root=$(cd "$(dirname "$0")" && pwd)
repo=${HKL_REPO:-Hyper-Kepler-Language/hkl}
mkdir -p "$root/build"

case "$(uname -s)" in
    Linux) os=linux ;;
    Darwin) os=macos ;;
    MINGW* | MSYS* | CYGWIN*) os=windows ;;
    *) echo "this system has no release of hkl: $(uname -s)" >&2; exit 2 ;;
esac
case "$(uname -m)" in
    x86_64 | amd64) arch=x64 ;;
    aarch64 | arm64) arch=arm64 ;;
    *) echo "this processor has no release of hkl: $(uname -m)" >&2; exit 2 ;;
esac
system="$os-$arch"
suffix=""
[ "$os" = windows ] && suffix=".exe"

if [ ! -f "$root/stage0" ]; then
    echo "the file stage0 names the release that builds the compiler, and there is none" >&2
    exit 2
fi
tag=$(head -n 1 "$root/stage0" | tr -d ' \r')
place="$root/build/stage0/$tag"
mkdir -p "$place"
stage0="$place/hklc$suffix"

# A bootstrap/ that is checked out at another release is moved to this one, if it can.
if [ -e "$root/bootstrap/.git" ] && [ -f "$root/bootstrap/VERSION" ] \
    && [ "$(tr -d ' \r\n' < "$root/bootstrap/VERSION")" != "$tag" ]; then
    git -C "$root/bootstrap" fetch -q origin "refs/tags/$tag:refs/tags/$tag" 2>/dev/null \
        && git -C "$root/bootstrap" checkout -q "$tag" 2>/dev/null || true
fi

if [ -f "$stage0" ]; then
    echo "== stage 0: hklc $tag, built before"
elif [ -f "$root/bootstrap/VERSION" ] && [ "$(tr -d ' \r\n' < "$root/bootstrap/VERSION")" = "$tag" ]; then
    # LLVM 15 and later want pointers written as `ptr`; before that as `i8*`.
    clang=${HKL_CC:-clang}
    major=$($clang --version | sed -n 's/.*version \([0-9][0-9]*\).*/\1/p' | head -n 1)
    if [ "${major:-15}" -ge 15 ]; then ir="hklc-$os.ll"; else ir="hklc-$os-typed.ll"; fi
    libs="-lm -pthread"
    [ "$os" = windows ] && libs="-Wl,/STACK:8388608"
    echo "== stage 0: clang builds hklc $tag from bootstrap/$ir"
    $clang -w -O1 "$root/bootstrap/$ir" -o "$stage0" $libs
else
    if [ -f "$root/bootstrap/VERSION" ]; then
        echo "bootstrap/ holds $(cat "$root/bootstrap/VERSION"), not $tag: the release is downloaded instead"
    fi
    if [ "$os" = windows ]; then archive="hkl-$system.zip"; else archive="hkl-$system.tar.gz"; fi
    echo "== stage 0: hklc $tag for $system, downloaded"
    curl -fsSL "https://github.com/$repo/releases/download/$tag/$archive" -o "$place/$archive"
    sum=$(tail -n +2 "$root/stage0" | tr -d '\r' | grep " $archive\$" | cut -d ' ' -f 1)
    if command -v sha256sum > /dev/null 2>&1; then
        got=$(sha256sum "$place/$archive" | cut -d ' ' -f 1)
    else
        got=$(shasum -a 256 "$place/$archive" | cut -d ' ' -f 1)
    fi
    if [ -z "$sum" ] || [ "$sum" != "$got" ]; then
        rm -f "$place/$archive"
        echo "$archive of $tag does not have the SHA-256 that stage0 says: it is not used" >&2
        exit 2
    fi
    if [ "$os" = windows ]; then
        (cd "$place" && unzip -q -o "$archive")
    else
        tar -xzf "$place/$archive" -C "$place"
    fi
    mv "$place/hkl-$system/hklc$suffix" "$stage0"
    rm -rf "$place/hkl-$system" "$place/$archive"
fi

echo "== stage 1: hklc $tag builds the compiler from src/"
"$stage0" build "$root/src/main.hkl" -o "$root/build/hklc1$suffix"
echo "== stage 2: the compiler builds itself"
"$root/build/hklc1$suffix" build "$root/src/main.hkl" -o "$root/build/hklc$suffix"
rm -f "$root/build/hklc1$suffix"
echo "Built $root/build/hklc$suffix"
