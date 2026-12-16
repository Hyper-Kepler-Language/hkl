#!/bin/sh
# Packages taken with git, from repositories that are made here, with tags, and
# reached with `file://` addresses. test.sh runs it after the libraries; it can run
# alone too:
#
#   sh tests/packages.sh [build/hklc]
#
# - `vec` has the tags v0.1.0, v0.1.1 (an annotated one), v0.2.0, and v0.3.0, whose
#   hkl.toml says 0.2.9; later v0.1.2 and v0.1.3-rc.1.
# - `geom` 1.0.0 takes `vec` "0.1" with git, and has the package `util` inside it,
#   which it names by its directory.
# - `app` takes `geom` "1" and `vec` "0.1".
#
# It checks which versions are taken, hkl.lock, a build without the repositories and
# without git, `hklc update`, and the errors: two packages that ask for versions that
# do not meet, a tag whose hkl.toml says another version, no tag that fits, a lock
# whose commit is gone, git missing, a repository that cannot be reached, a package
# without a version, and a package taken with git that names a directory outside it.
#
# Everything is made in build/packages, with a cache of its own (HKL_CACHE).

root=$(cd "$(dirname "$0")/.." && pwd)
cd "$root"
suffix=""
case "$(uname -s)" in MINGW* | MSYS* | CYGWIN*) suffix=".exe" ;; esac
hklc="${1:-build/hklc$suffix}"
case "$hklc" in /*) ;; *) hklc="$root/$hklc" ;; esac
out="$root/build/packages"
failed=0

rm -rf "$out"
mkdir -p "$out"
HKL_CACHE="$out/cache"
export HKL_CACHE
# What `PATH` is for hklc, when it is to find no git.
run_path=""

# Writes a file; its lines are the arguments after the path.
write() {
    path="$1"
    shift
    mkdir -p "$(dirname "$path")"
    printf '%s\n' "$@" > "$path"
}

# Runs git in a directory, as nobody in particular.
in_git() {
    dir="$1"
    shift
    git -C "$dir" -c user.name=hkl -c user.email=hkl@example.invalid -c commit.gpgsign=false -c tag.gpgsign=false -c init.defaultBranch=main -c core.autocrlf=false "$@" > /dev/null 2>&1 || {
        echo "git $* failed in $dir"
        exit 1
    }
}

# Commits everything in a repository and tags it; `annotated` as the third argument
# makes an annotated tag.
add_tag() {
    in_git "$1" add -A
    in_git "$1" commit -q -m "$2"
    if [ "$3" = annotated ]; then
        in_git "$1" tag -a -m "$2" "$2"
    else
        in_git "$1" tag "$2"
    fi
}

# The `file://` address of a directory.
address() {
    dir=$(cd "$1" && { pwd -W 2> /dev/null || pwd; })
    case "$dir" in /*) echo "file://$dir" ;; *) echo "file:///$dir" ;; esac
}

result() {
    if [ "$1" = 1 ]; then
        echo "ok packages: $2"
    else
        echo "FAILED packages: $2 (exit code $code):"
        echo "$said"
        failed=$((failed + 1))
    fi
}

# Whether `said` holds every argument.
says_all() {
    for part in "$@"; do
        case "$said" in *"$part"*) ;; *) return 1 ;; esac
    done
    return 0
}

# hklc succeeds, and says each of the arguments after the words: works label "words" parts...
works() {
    label="$1"
    words="$2"
    shift 2
    # shellcheck disable=SC2086
    said=$(PATH="${run_path:-$PATH}" "$hklc" $words 2>&1)
    code=$?
    said=$(printf "%s" "$said" | tr -d "\r")
    passed=0
    [ $code -eq 0 ] && says_all "$@" && passed=1
    result $passed "$label"
}

# hklc fails, and says each of the arguments after the words.
fails() {
    label="$1"
    words="$2"
    shift 2
    # shellcheck disable=SC2086
    said=$(PATH="${run_path:-$PATH}" "$hklc" $words 2>&1)
    code=$?
    said=$(printf "%s" "$said" | tr -d "\r")
    passed=0
    [ $code -ne 0 ] && says_all "$@" && passed=1
    result $passed "$label"
}

# A file holds the second argument and not the third, if one is given.
file_has() {
    label="$1"
    said=$(cat "$2" 2> /dev/null)
    code=0
    passed=0
    if says_all "$3"; then
        passed=1
        if [ -n "$4" ]; then
            case "$said" in *"$4"*) passed=0 ;; esac
        fi
    fi
    result $passed "$label"
}

# A program that takes packages with git: `hkl.toml` with the dependencies in the
# second argument (lines with `|` between them), and the main file in the third.
program() {
    dir="$out/$1"
    write "$dir/hkl.toml" '[package]' "name = \"$1\"" 'version = "0.1.0"' '' '[dependencies]'
    printf '%s\n' "$2" | tr '|' '\n' >> "$dir/hkl.toml"
    write "$dir/main.hkl" "$3"
}

# ----- the repositories -----
repos="$out/repos"
vec="$repos/vec"
mkdir -p "$vec"
in_git "$vec" init -q
for step in 0.1.0:100:plain 0.1.1:101:annotated 0.2.0:200:plain; do
    version=${step%%:*}
    rest=${step#*:}
    value=${rest%%:*}
    kind=${rest#*:}
    write "$vec/hkl.toml" '[package]' 'name = "vec"' "version = \"$version\""
    write "$vec/lib.hkl" "public int vec_version() { return $value; }"
    add_tag "$vec" "v$version" "$kind"
done
# A tag whose hkl.toml says another version, and tags that are no versions.
write "$vec/hkl.toml" '[package]' 'name = "vec"' 'version = "0.2.9"'
add_tag "$vec" v0.3.0
in_git "$vec" tag release-1
in_git "$vec" tag v1.0
vec_address=$(address "$vec")

geom="$repos/geom"
mkdir -p "$geom"
in_git "$geom" init -q
write "$geom/hkl.toml" '[package]' 'name = "geom"' 'version = "1.0.0"' '' '[dependencies]' "vec = { git = \"$vec_address\", version = \"0.1\" }" 'util = "util"'
write "$geom/lib.hkl" 'import util;' 'import vec;' '' 'public int geom_value() { return vec_version() * 10 + util_value(); }'
write "$geom/util/hkl.toml" '[package]' 'name = "util"'
write "$geom/util/lib.hkl" 'public int util_value() { return 7; }'
add_tag "$geom" v1.0.0
geom_address=$(address "$geom")

# A package that names a directory outside it, and one without a version.
outside="$repos/outside"
mkdir -p "$outside"
in_git "$outside" init -q
write "$outside/hkl.toml" '[package]' 'name = "outside"' 'version = "0.1.0"' '' '[dependencies]' 'geom = "../geom"'
write "$outside/lib.hkl" 'public int outside_value() { return 1; }'
add_tag "$outside" v0.1.0
unversioned="$repos/unversioned"
mkdir -p "$unversioned"
in_git "$unversioned" init -q
write "$unversioned/hkl.toml" '[package]' 'name = "unversioned"'
write "$unversioned/lib.hkl" 'public int unversioned_value() { return 1; }'
add_tag "$unversioned" v0.1.0

# ----- a program -----
program app "geom = { git = \"$geom_address\", version = \"1\" }|vec = { git = \"$vec_address\", version = \"0.1\" }" 'import geom;
import std::io;
import vec;

int main() {
    print_int(geom_value());
    println("");
    print_int(vec_version());
    println("");
    return 0;
}'
app="$out/app/main.hkl"
lock="$out/app/hkl.lock"
newline='
'

# The newest versions that fit: vec 0.1.1 for both, geom 1.0.0 with its `util`.
works 'run, the newest versions that fit' "run $app" "1017${newline}101"
file_has 'hkl.lock is written' "$lock" "git = \"$vec_address\"${newline}version = \"0.1.1\"${newline}commit = \""
file_has 'hkl.lock has geom' "$lock" "git = \"$geom_address\"${newline}version = \"1.0.0\"${newline}commit = \""
works '--verbose shows the versions' "build --verbose $app -o $out/built_app$suffix" 'package app 0.1.0' "package vec 0.1.1 from $vec_address at " "package geom 1.0.0 from $geom_address at "

# Without the repositories and without git: the lock and the cache are enough.
mv "$repos" "$out/repos-away"
run_path="$out/nothing"
works 'check without the network and without git' "check $app"
run_path=""
mv "$out/repos-away" "$repos"

# A new version is not taken until `hklc update`.
write "$vec/hkl.toml" '[package]' 'name = "vec"' 'version = "0.1.2"'
write "$vec/lib.hkl" 'public int vec_version() { return 102; }'
add_tag "$vec" v0.1.2
# A pre-release is taken only by a requirement that names one.
write "$vec/hkl.toml" '[package]' 'name = "vec"' 'version = "0.1.3-rc.1"'
write "$vec/lib.hkl" 'public int vec_version() { return 103; }'
add_tag "$vec" v0.1.3-rc.1
works 'check keeps the version of the lock' "check $app"
file_has 'hkl.lock keeps 0.1.1' "$lock" 'version = "0.1.1"' 'version = "0.1.2"'
cd "$out/app"
works 'update vec' 'update vec' '0.1.1 -> 0.1.2'
works 'update, when nothing is newer' 'update' 'is up to date'
fails 'update of a name no package imports' 'update nothing' 'as `nothing`'
cd "$root"
file_has 'hkl.lock has 0.1.2' "$lock" 'version = "0.1.2"' 'version = "0.1.1"'
works 'run with the version update took' "run $app" "1027${newline}102"
program pre "vec = { git = \"$vec_address\", version = \"0.1.3-rc.1\" }" 'import vec;
int main() { return vec_version() - 103; }'
works 'a requirement that names a pre-release' "check $out/pre/main.hkl"
file_has 'hkl.lock has the pre-release' "$out/pre/hkl.lock" 'version = "0.1.3-rc.1"'

# ----- errors -----
program conflict "geom = { git = \"$geom_address\", version = \"1\" }|vec = { git = \"$vec_address\", version = \"0.2\" }" 'import geom;
int main() { return geom_value() - 1027; }'
fails 'two packages ask for versions that do not meet' "check $out/conflict/main.hkl" "no version of \`$vec_address\` fits all that ask for it" '`conflict` 0.1.0 asks for `vec` "0.2"' '`geom` 1.0.0 asks for `vec` "0.1"' 'its tags are v0.1.0, v0.1.1, v0.1.2, v0.1.3-rc.1, v0.2.0, v0.3.0'

program mismatch "vec = { git = \"$vec_address\", version = \"0.3\" }" 'import vec;
int main() { return 0; }'
fails 'a tag whose hkl.toml says another version' "check $out/mismatch/main.hkl" "the tag v0.3.0 of \`$vec_address\` is for version 0.3.0" 'says `version = "0.2.9"`'

program no_tag "vec = { git = \"$vec_address\", version = \"0.9\" }" 'import vec;
int main() { return 0; }'
fails 'no tag that fits' "check $out/no_tag/main.hkl" "no tag of \`$vec_address\` is a version that \`no_tag\` 0.1.0 takes for \`vec\` with \`version = \"0.9\"\`"

program gone "vec = { git = \"$vec_address\", version = \"0.1\" }" 'import vec;
int main() { return 0; }'
write "$out/gone/hkl.lock" '[[package]]' "git = \"$vec_address\"" 'version = "0.1.1"' 'commit = "1111111111111111111111111111111111111111"'
fails 'a lock whose commit is gone' "check $out/gone/main.hkl" 'at the commit 1111111111111111111111111111111111111111, which the repository does not have: `hklc update vec`'

nowhere=$(address "$out")/nowhere
program unreachable "vec = { git = \"$nowhere\", version = \"0.1\" }" 'import vec;
int main() { return 0; }'
fails 'a repository that cannot be reached' "check $out/unreachable/main.hkl" "fetching \`$nowhere\` failed: "

program outside_app "outside = { git = \"$(address "$outside")\", version = \"0.1\" }" 'import outside;
int main() { return 0; }'
fails 'a package taken with git that names a directory outside it' "check $out/outside_app/main.hkl" 'the dependency `geom` of ' 'is a directory outside its package'

program unversioned_app "unversioned = { git = \"$(address "$unversioned")\", version = \"0.1\" }" 'import unversioned;
int main() { return 0; }'
fails 'a package without a version' "check $out/unversioned_app/main.hkl" 'is for version 0.1.0' 'names no version'

program no_git "vec = { git = \"$vec_address\", version = \"0.2\" }" 'import vec;
int main() { return 0; }'
run_path="$out/nothing"
fails 'git missing' "check $out/no_git/main.hkl" 'packages are taken with the program `git`, and it cannot be started'
run_path=""

[ $failed -eq 0 ]
