# Packages taken with git, from repositories that are made here, with tags, and
# reached with `file://` addresses. test.ps1 runs it after the libraries; it can run
# alone too:
#
#   .\tests\packages.ps1 [-Hklc build\hklc.exe]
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
# Then `hklc import`: `vec` as a common package (`HKL_COMMON` names the repositories
# here), `geom` with `git:`, versions with `@`, into an hkl.toml with `\r\n` and
# comments that stay; a dependency that is there already, an hkl.toml that is put back
# when the versions do not fit, the errors, and a build of what was imported without
# the repositories and without git.
#
# Then `hklc new`: the files it writes, byte for byte, the program in them checked and
# run, git seeing only those files after builds, a common package imported into it, a
# parent directory whose name is not ASCII, an empty directory that is there already,
# and the errors, which change nothing: names that no package can have, a directory
# that is not empty, and a file of that name.
#
# Everything is made in build\packages, with a cache of its own (HKL_CACHE).

param(
    [string]$Hklc = ''
)

$ErrorActionPreference = 'Stop'
$root = Split-Path $PSScriptRoot
if (-not $Hklc) { $Hklc = Join-Path $root 'build\hklc.exe' }
$Hklc = (Resolve-Path $Hklc).Path
$out = Join-Path $root 'build\packages'
$script:failed = 0

if (Test-Path $out) { Remove-Item -Recurse -Force $out }
New-Item -ItemType Directory -Force $out | Out-Null
$savedCache = $env:HKL_CACHE
$savedPath = $env:PATH
$savedCommon = $env:HKL_COMMON
$env:HKL_CACHE = Join-Path $out 'cache'

# Writes a file with lines that end in `\n`.
function Write-Text([string]$Path, [string[]]$Lines) {
    New-Item -ItemType Directory -Force (Split-Path $Path) | Out-Null
    [IO.File]::WriteAllText($Path, (($Lines -join "`n") + "`n"))
}

# Runs git in a directory, as nobody in particular, and stops at a failure.
function Invoke-Git([string]$Dir, [string[]]$Words) {
    $stopping = $ErrorActionPreference
    $ErrorActionPreference = 'Continue'
    & git -C $Dir -c user.name=hkl -c user.email=hkl@example.invalid -c commit.gpgsign=false -c tag.gpgsign=false -c init.defaultBranch=main -c core.autocrlf=false @Words 2>&1 | Out-Null
    $code = $LASTEXITCODE
    $ErrorActionPreference = $stopping
    if ($code -ne 0) { throw "git $($Words -join ' ') failed in $Dir" }
}

# Commits everything in a repository and tags it.
function Add-Tag([string]$Dir, [string]$Tag, [switch]$Annotated) {
    Invoke-Git $Dir @('add', '-A')
    Invoke-Git $Dir @('commit', '-q', '-m', $Tag)
    if ($Annotated) { Invoke-Git $Dir @('tag', '-a', '-m', $Tag, $Tag) } else { Invoke-Git $Dir @('tag', $Tag) }
}

# The `file://` address of a directory.
function Get-Address([string]$Dir) {
    return 'file:///' + ((Resolve-Path $Dir).Path -replace '\\', '/')
}

# Runs hklc, and gives its exit code and everything it wrote.
function Invoke-Hklc([string[]]$Words) {
    $stopping = $ErrorActionPreference
    $ErrorActionPreference = 'Continue'
    $lines = & $Hklc @Words 2>&1 | ForEach-Object { "$_" }
    $code = $LASTEXITCODE
    $ErrorActionPreference = $stopping
    return @{ Code = $code; Text = (($lines | ForEach-Object { $_ }) -join "`n") }
}

function Write-Result([bool]$Passed, [string]$Label, $Result) {
    if ($Passed) {
        Write-Host "ok packages: $Label"
    } else {
        Write-Host "FAILED packages: $Label (exit code $($Result.Code)):"
        Write-Host $Result.Text
        $script:failed += 1
    }
}

# hklc succeeds, and says each of `Wanted`.
function Test-Works([string]$Label, [string[]]$Words, [string[]]$Wanted = @()) {
    $result = Invoke-Hklc $Words
    $passed = $result.Code -eq 0
    foreach ($part in $Wanted) { if (-not $result.Text.Contains($part)) { $passed = $false } }
    Write-Result $passed $Label $result
}

# hklc fails, and says each of `Wanted`.
function Test-Fails([string]$Label, [string[]]$Words, [string[]]$Wanted) {
    $result = Invoke-Hklc $Words
    $passed = $result.Code -ne 0
    foreach ($part in $Wanted) { if (-not $result.Text.Contains($part)) { $passed = $false } }
    Write-Result $passed $Label $result
}

# A file holds each of `Wanted` and none of `Unwanted`.
function Test-File([string]$Label, [string]$Path, [string[]]$Wanted, [string[]]$Unwanted = @()) {
    $text = if (Test-Path $Path) { (Get-Content -Raw $Path) -replace "`r", '' } else { '' }
    $passed = $text.Length -gt 0
    foreach ($part in $Wanted) { if (-not $text.Contains($part)) { $passed = $false } }
    foreach ($part in $Unwanted) { if ($text.Contains($part)) { $passed = $false } }
    Write-Result $passed $Label @{ Code = 0; Text = $text }
}

# A program that takes packages with git: `hkl.toml` with these dependencies, and a
# `main.hkl` that imports the first.
function New-Program([string]$Name, [string[]]$Dependencies, [string[]]$Main) {
    $dir = Join-Path $out $Name
    Write-Text (Join-Path $dir 'hkl.toml') (@('[package]', "name = `"$Name`"", 'version = "0.1.0"', '', '[dependencies]') + $Dependencies)
    Write-Text (Join-Path $dir 'main.hkl') $Main
    return (Join-Path $dir 'main.hkl')
}

try {
    # ----- the repositories -----
    $repos = Join-Path $out 'repos'
    $vec = Join-Path $repos 'vec'
    New-Item -ItemType Directory -Force $vec | Out-Null
    Invoke-Git $vec @('init', '-q')
    foreach ($step in @(@('0.1.0', '100', $false), @('0.1.1', '101', $true), @('0.2.0', '200', $false))) {
        Write-Text (Join-Path $vec 'hkl.toml') @('[package]', 'name = "vec"', "version = `"$($step[0])`"")
        Write-Text (Join-Path $vec 'lib.hkl') @("public int vec_version() { return $($step[1]); }")
        Add-Tag $vec "v$($step[0])" -Annotated:$step[2]
    }
    # A tag whose hkl.toml says another version, and tags that are no versions.
    Write-Text (Join-Path $vec 'hkl.toml') @('[package]', 'name = "vec"', 'version = "0.2.9"')
    Add-Tag $vec 'v0.3.0'
    Invoke-Git $vec @('tag', 'release-1')
    Invoke-Git $vec @('tag', 'v1.0')
    $vecAddress = Get-Address $vec

    $geom = Join-Path $repos 'geom'
    New-Item -ItemType Directory -Force $geom | Out-Null
    Invoke-Git $geom @('init', '-q')
    Write-Text (Join-Path $geom 'hkl.toml') @('[package]', 'name = "geom"', 'version = "1.0.0"', '', '[dependencies]', "vec = { git = `"$vecAddress`", version = `"0.1`" }", 'util = "util"')
    Write-Text (Join-Path $geom 'lib.hkl') @('import util;', 'import vec;', '', 'public int geom_value() { return vec_version() * 10 + util_value(); }')
    Write-Text (Join-Path $geom 'util\hkl.toml') @('[package]', 'name = "util"')
    Write-Text (Join-Path $geom 'util\lib.hkl') @('public int util_value() { return 7; }')
    Add-Tag $geom 'v1.0.0'
    $geomAddress = Get-Address $geom

    # A package that names a directory outside it, and one without a version.
    $outside = Join-Path $repos 'outside'
    New-Item -ItemType Directory -Force $outside | Out-Null
    Invoke-Git $outside @('init', '-q')
    Write-Text (Join-Path $outside 'hkl.toml') @('[package]', 'name = "outside"', 'version = "0.1.0"', '', '[dependencies]', 'geom = "../geom"')
    Write-Text (Join-Path $outside 'lib.hkl') @('public int outside_value() { return 1; }')
    Add-Tag $outside 'v0.1.0'
    $unversioned = Join-Path $repos 'unversioned'
    New-Item -ItemType Directory -Force $unversioned | Out-Null
    Invoke-Git $unversioned @('init', '-q')
    Write-Text (Join-Path $unversioned 'hkl.toml') @('[package]', 'name = "unversioned"')
    Write-Text (Join-Path $unversioned 'lib.hkl') @('public int unversioned_value() { return 1; }')
    Add-Tag $unversioned 'v0.1.0'

    # ----- a program -----
    $app = New-Program 'app' @("geom = { git = `"$geomAddress`", version = `"1`" }", "vec = { git = `"$vecAddress`", version = `"0.1`" }") @(
        'import geom;', 'import std::io;', 'import vec;', '',
        'int main() {', '    print_int(geom_value());', '    println("");', '    print_int(vec_version());', '    println("");', '    return 0;', '}')
    $appDir = Split-Path $app
    $lock = Join-Path $appDir 'hkl.lock'

    # The newest versions that fit: vec 0.1.1 for both, geom 1.0.0 with its `util`.
    Test-Works 'run, the newest versions that fit' @('run', $app) @("1017`n101")
    Test-File 'hkl.lock is written' $lock @("git = `"$vecAddress`"`nversion = `"0.1.1`"`ncommit = `"", "git = `"$geomAddress`"`nversion = `"1.0.0`"`ncommit = `"")
    Test-Works '--verbose shows the versions' @('build', '--verbose', $app, '-o', (Join-Path $out 'built_app.exe')) @('package app 0.1.0', "package vec 0.1.1 from $vecAddress at ", "package geom 1.0.0 from $geomAddress at ")

    # Without the repositories and without git: the lock and the cache are enough.
    Rename-Item $repos 'repos-away'
    $env:PATH = Join-Path $out 'nothing'
    Test-Works 'check without the network and without git' @('check', $app)
    $env:PATH = $savedPath
    Rename-Item (Join-Path $out 'repos-away') 'repos'

    # A new version is not taken until `hklc update`.
    Write-Text (Join-Path $vec 'hkl.toml') @('[package]', 'name = "vec"', 'version = "0.1.2"')
    Write-Text (Join-Path $vec 'lib.hkl') @('public int vec_version() { return 102; }')
    Add-Tag $vec 'v0.1.2'
    # A pre-release is taken only by a requirement that names one.
    Write-Text (Join-Path $vec 'hkl.toml') @('[package]', 'name = "vec"', 'version = "0.1.3-rc.1"')
    Write-Text (Join-Path $vec 'lib.hkl') @('public int vec_version() { return 103; }')
    Add-Tag $vec 'v0.1.3-rc.1'
    Test-Works 'check keeps the version of the lock' @('check', $app)
    Test-File 'hkl.lock keeps 0.1.1' $lock @('version = "0.1.1"') @('version = "0.1.2"')
    Push-Location $appDir
    try {
        Test-Works 'update vec' @('update', 'vec') @('0.1.1 -> 0.1.2')
        Test-Works 'update, when nothing is newer' @('update') @('is up to date')
        Test-Fails 'update of a name no package imports' @('update', 'nothing') @('as `nothing`')
    } finally {
        Pop-Location
    }
    Test-File 'hkl.lock has 0.1.2' $lock @('version = "0.1.2"') @('version = "0.1.1"')
    Test-Works 'run with the version update took' @('run', $app) @("1027`n102")
    $program = New-Program 'pre' @("vec = { git = `"$vecAddress`", version = `"0.1.3-rc.1`" }") @('import vec;', 'int main() { return vec_version() - 103; }')
    Test-Works 'a requirement that names a pre-release' @('check', $program)
    Test-File 'hkl.lock has the pre-release' (Join-Path (Split-Path $program) 'hkl.lock') @('version = "0.1.3-rc.1"')

    # ----- errors -----
    $program = New-Program 'conflict' @("geom = { git = `"$geomAddress`", version = `"1`" }", "vec = { git = `"$vecAddress`", version = `"0.2`" }") @('import geom;', 'int main() { return geom_value() - 1027; }')
    Test-Fails 'two packages ask for versions that do not meet' @('check', $program) @("no version of ``$vecAddress`` fits all that ask for it", '`conflict` 0.1.0 asks for `vec` "0.2"', '`geom` 1.0.0 asks for `vec` "0.1"', 'its tags are v0.1.0, v0.1.1, v0.1.2, v0.1.3-rc.1, v0.2.0, v0.3.0')

    $program = New-Program 'mismatch' @("vec = { git = `"$vecAddress`", version = `"0.3`" }") @('import vec;', 'int main() { return 0; }')
    Test-Fails 'a tag whose hkl.toml says another version' @('check', $program) @("the tag v0.3.0 of ``$vecAddress`` is for version 0.3.0", 'says `version = "0.2.9"`')

    $program = New-Program 'no_tag' @("vec = { git = `"$vecAddress`", version = `"0.9`" }") @('import vec;', 'int main() { return 0; }')
    Test-Fails 'no tag that fits' @('check', $program) @("no tag of ``$vecAddress`` is a version that ``no_tag`` 0.1.0 takes for ``vec`` with ``version = `"0.9`"``")

    $program = New-Program 'gone' @("vec = { git = `"$vecAddress`", version = `"0.1`" }") @('import vec;', 'int main() { return 0; }')
    Write-Text (Join-Path (Split-Path $program) 'hkl.lock') @('[[package]]', "git = `"$vecAddress`"", 'version = "0.1.1"', 'commit = "1111111111111111111111111111111111111111"')
    Test-Fails 'a lock whose commit is gone' @('check', $program) @('at the commit 1111111111111111111111111111111111111111, which the repository does not have: `hklc update vec`')

    $program = New-Program 'unreachable' @("vec = { git = `"file:///$($out -replace '\\', '/')/nowhere`", version = `"0.1`" }") @('import vec;', 'int main() { return 0; }')
    Test-Fails 'a repository that cannot be reached' @('check', $program) @('fetching `file:///', 'failed: ')

    $program = New-Program 'outside_app' @("outside = { git = `"$(Get-Address $outside)`", version = `"0.1`" }") @('import outside;', 'int main() { return 0; }')
    Test-Fails 'a package taken with git that names a directory outside it' @('check', $program) @('the dependency `geom` of ', 'is a directory outside its package')

    $program = New-Program 'unversioned_app' @("unversioned = { git = `"$(Get-Address $unversioned)`", version = `"0.1`" }") @('import unversioned;', 'int main() { return 0; }')
    Test-Fails 'a package without a version' @('check', $program) @('is for version 0.1.0', 'names no version')

    $program = New-Program 'no_git' @("vec = { git = `"$vecAddress`", version = `"0.2`" }") @('import vec;', 'int main() { return 0; }')
    $env:PATH = Join-Path $out 'nothing'
    Test-Fails 'git missing' @('check', $program) @('packages are taken with the program `git`, and it cannot be started')
    $env:PATH = $savedPath

    # ----- hklc import -----
    # A common package is the repository that `HKL_COMMON` names with the package's
    # name after it: here those above.
    $common = (Get-Address $repos) + '/'
    $env:HKL_COMMON = $common
    $untagged = Join-Path $repos 'untagged'
    New-Item -ItemType Directory -Force $untagged | Out-Null
    Invoke-Git $untagged @('init', '-q')
    Write-Text (Join-Path $untagged 'hkl.toml') @('[package]', 'name = "untagged"', 'version = "0.1.0"')
    Invoke-Git $untagged @('add', '-A')
    Invoke-Git $untagged @('commit', '-q', '-m', 'first')

    # hkl.toml with `\r\n`, comments, no `[dependencies]` and no end at its last line.
    $imports = Join-Path $out 'imports'
    New-Item -ItemType Directory -Force $imports | Out-Null
    $importsToml = Join-Path $imports 'hkl.toml'
    $first = "# A program that imports.`r`n[package]`r`nname = `"imports`"  # its name`r`nversion = `"0.1.0`"`r`n`r`n[link]`r`nlibraries = []  # none"
    [IO.File]::WriteAllText($importsToml, $first)
    Write-Text (Join-Path $imports 'main.hkl') @('import geom;', 'import std::io;', 'import vec;', '',
        'int main() {', '    print_int(geom_value());', '    println("");', '    print_int(vec_version());', '    println("");', '    return 0;', '}')
    $empty = Join-Path $out 'empty'
    New-Item -ItemType Directory -Force $empty | Out-Null
    Push-Location $empty
    try {
        Test-Fails 'import without hkl.toml' @('import', 'vec') @('`hklc import` adds the dependency to the `hkl.toml` of the package of the current directory, and there is none in', 'with `[package]` and `name = "..."` under it')
    } finally {
        Pop-Location
    }
    Push-Location $imports
    try {
        # The newest release of vec is 0.3.0, whose hkl.toml says 0.2.9.
        Test-Fails 'import of a version whose hkl.toml says another' @('import', 'vec') @('the tag v0.3.0 of `', 'says `version = "0.2.9"`')
        $passed = [IO.File]::ReadAllText($importsToml) -ceq $first -and -not (Test-Path (Join-Path $imports 'hkl.lock'))
        Write-Result $passed 'a failed import leaves hkl.toml as it was' @{ Code = 0; Text = [IO.File]::ReadAllText($importsToml) }
        Test-Fails 'import of no name of a package' @('import', 'Vec-2') @('`Vec-2` is no name of a common package')
        Test-Fails 'import of a version no tag has' @('import', 'vec@0.9') @("no tag of ``${common}vec`` is a version that ``version = `"0.9`"`` takes: its tags are v0.1.0, v0.1.1, v0.1.2, v0.1.3-rc.1, v0.2.0, v0.3.0")
        Test-Fails 'import of no version requirement' @('import', 'vec@latest') @('`latest` in `hklc import vec@latest` is no version requirement')
        Test-Works 'import of a common package at a version' @('import', 'vec@0.1') @("added vec 0.1.2 (${common}vec) to hkl.toml")
        Test-Works 'import of a package that is there' @('import', 'vec') @("vec (${common}vec) is a dependency in hkl.toml already, with ``version = `"0.1`"``")
        Test-Works 'import with git: and the newest version' @('import', "git:$geomAddress") @("added geom 1.0.0 ($geomAddress) to hkl.toml")
        # A comment on the line of vec stays when its version changes.
        [IO.File]::WriteAllText($importsToml, [IO.File]::ReadAllText($importsToml).Replace('version = "0.1" }', 'version = "0.1" }  # vectors'))
        $before = [IO.File]::ReadAllText($importsToml)
        Test-Fails 'import of a version another package does not take' @('import', 'vec@0.2') @("no version of ``${common}vec`` fits all that ask for it")
        Write-Result ([IO.File]::ReadAllText($importsToml) -ceq $before) 'hkl.toml is put back when the versions do not fit' @{ Code = 0; Text = [IO.File]::ReadAllText($importsToml) }
        Test-Works 'import of a package that is there at another version' @('import', 'vec@0.1.1') @("changed vec to ``version = `"0.1.1`"``, taking 0.1.2 (${common}vec), in hkl.toml")
        Test-Fails 'import of a repository that cannot be reached' @('import', "git:file:///$($out -replace '\\', '/')/nowhere") @('fetching `file:///', 'failed: ')
        Test-Fails 'import of a common package that is not there' @('import', 'nothing') @("fetching ``${common}nothing`` failed: ")
        Test-Fails 'import of a repository without versions' @('import', "git:$(Get-Address $untagged)") @('has no version to import: it has no tag `vMAJOR.MINOR.PATCH`')
    } finally {
        Pop-Location
    }
    $text = [IO.File]::ReadAllText($importsToml)
    $wanted = "# A program that imports.`r`n[package]`r`nname = `"imports`"  # its name`r`nversion = `"0.1.0`"`r`n`r`n[link]`r`nlibraries = []  # none`r`n`r`n[dependencies]`r`nvec = { git = `"${common}vec`", version = `"0.1.1`" }  # vectors`r`ngeom = { git = `"$geomAddress`", version = `"1`" }`r`n"
    Write-Result ($text -ceq $wanted) 'hkl.toml after the imports, with its comments and line ends' @{ Code = 0; Text = $text }
    Test-File 'hkl.lock after the imports' (Join-Path $imports 'hkl.lock') @("git = `"${common}vec`"`nversion = `"0.1.2`"", "git = `"$geomAddress`"`nversion = `"1.0.0`"")

    # A name that the package has for a directory already, with `git:` and a version:
    # the name is the one in the repository's hkl.toml.
    $taken = New-Program 'imports_taken' @('vec = "../vec"') @('int main() { return 0; }')
    Push-Location (Split-Path $taken)
    try {
        Test-Fails 'import of a name the package has already' @('import', "git:$vecAddress@0.2") @('has a dependency `vec` already, the directory `../vec`: change it there')
    } finally {
        Pop-Location
    }

    # ----- hklc new -----
    # The name of the parent directory is not ASCII: a-umlaut and the two characters of
    # "Japan", made from their characters as this script is read in the code page.
    $news = Join-Path $out "neu_$([char]0x00E4)_$([char]0x65E5)$([char]0x672C)"
    New-Item -ItemType Directory -Force $news | Out-Null
    $newToml = "[package]`nname = `"app`"`nversion = `"0.1.0`"`n"
    $newMain = "import std::io;`n`nint main() {`n    println(`"hello from app`");`n    return 0;`n}`n"
    $newIgnored = "# What ``hklc build`` makes.`nbuild/`n/main`n*.exe`n*.pdb`n*.ilk`n*.dSYM/`n*.ll`n"
    $newSaid = "wrote app/hkl.toml`nwrote app/main.hkl`nwrote app/.gitignore`n`nnext:`n    cd app`n    hklc run main.hkl      (build the program and run it)`n    hklc import sqlite3    (add a common package, here the one for SQLite)"
    # The text of a file, where every byte is one character, so that a byte order mark
    # or another line end is a difference.
    function Test-Bytes([string]$Label, [string]$Path, [string]$Wanted) {
        $text = if (Test-Path -LiteralPath $Path) { [Text.Encoding]::GetEncoding(28591).GetString([IO.File]::ReadAllBytes($Path)) } else { 'no such file' }
        Write-Result ($text -ceq $Wanted) $Label @{ Code = 0; Text = $text }
    }
    # The names of what is in a directory, hidden or not.
    function Get-Names([string]$Dir) {
        return (@(Get-ChildItem -Force -LiteralPath $Dir | ForEach-Object { $_.Name } | Sort-Object) -join ' ')
    }
    Push-Location $news
    try {
        $result = Invoke-Hklc @('new', 'app')
        Write-Result ($result.Code -eq 0 -and $result.Text -ceq $newSaid) 'new says what it wrote and what is next' $result
        $app = Join-Path $news 'app'
        $names = Get-Names $app
        Write-Result ($names -ceq '.gitignore hkl.toml main.hkl') 'new writes three files' @{ Code = 0; Text = $names }
        Test-Bytes 'hkl.toml of a new package' (Join-Path $app 'hkl.toml') $newToml
        Test-Bytes 'main.hkl of a new package' (Join-Path $app 'main.hkl') $newMain
        Test-Bytes '.gitignore of a new package' (Join-Path $app '.gitignore') $newIgnored
        Push-Location 'app'
        try {
            $result = Invoke-Hklc @('check', 'main.hkl')
            Write-Result ($result.Code -eq 0 -and $result.Text -ceq 'main.hkl: ok, 1 declarations') 'check of a new package, without a warning' $result
            $result = Invoke-Hklc @('run', 'main.hkl')
            Write-Result ($result.Code -eq 0 -and $result.Text -ceq 'hello from app') 'run of a new package' $result
            # Everything a build makes there is in .gitignore.
            Test-Works 'build of a new package' @('build', 'main.hkl')
            Test-Works 'build --debug --keep-llvm of a new package' @('build', '--debug', '--keep-llvm', 'main.hkl')
            Invoke-Git $app @('init', '-q')
            $seen = @(& git -C $app status --porcelain --untracked-files=all) -join ' '
            Write-Result ($seen -ceq '?? .gitignore ?? hkl.toml ?? main.hkl') 'git sees only the files of a new package after its builds' @{ Code = 0; Text = $seen }
            Test-Works 'import into a new package' @('import', 'vec@0.1') @("added vec 0.1.2 (${common}vec) to hkl.toml")
            Test-Bytes 'hkl.toml of a new package after the import' (Join-Path $app 'hkl.toml') ($newToml + "`n[dependencies]`nvec = { git = `"${common}vec`", version = `"0.1`" }`n")
            Test-Works 'check of a new package after the import' @('check', 'main.hkl')
        } finally {
            Pop-Location
        }
        New-Item -ItemType Directory 'bare' | Out-Null
        Test-Works 'new in an empty directory that is there' @('new', 'bare') @('wrote bare/hkl.toml', 'wrote bare/main.hkl', 'wrote bare/.gitignore')
        Test-Works 'check of the package in it' @('check', 'bare/main.hkl')

        New-Item -ItemType Directory 'full' | Out-Null
        [IO.File]::WriteAllText((Join-Path $news 'full\.hidden'), 'kept')
        Test-Fails 'new in a directory that is not empty' @('new', 'full') @('error: the directory `full` is there already and is not empty')
        $names = Get-Names (Join-Path $news 'full')
        Write-Result ($names -ceq '.hidden') 'a directory that is not empty gets no file' @{ Code = 0; Text = $names }
        Test-Bytes 'a directory that is not empty keeps its file' (Join-Path $news 'full\.hidden') 'kept'
        [IO.File]::WriteAllText((Join-Path $news 'taken'), 'kept')
        Test-Fails 'new with the name of a file' @('new', 'taken') @('error: `taken` is there already and is not a directory')
        Test-Bytes 'a file of that name stays' (Join-Path $news 'taken') 'kept'
        foreach ($name in @('App', '2d', '_app', 'my-app', 'a/b', '..', '.', 'type')) {
            Test-Fails "new with the name $name" @('new', $name) @("error: ``$name`` cannot be the name of a package")
        }
        Test-Fails 'new with the name of the standard library' @('new', 'std') @('error: `std` cannot be the name of a package')
        Test-Fails 'new without a name' @('new') @('usage: hklc new <name>')
        $names = Get-Names $news
        Write-Result ($names -ceq 'app bare full taken') 'a name that no package can have makes nothing' @{ Code = 0; Text = $names }
    } finally {
        Pop-Location
    }

    # What was imported builds without the repositories, and is checked without git.
    $importsMain = Join-Path $imports 'main.hkl'
    Rename-Item $repos 'repos-away'
    $env:PATH = Join-Path $out 'nothing'
    Test-Works 'check of the imports without the network and without git' @('check', $importsMain)
    $env:PATH = $savedPath
    Test-Works 'run of the imports without the network' @('run', $importsMain) @("1027`n102")
    Rename-Item (Join-Path $out 'repos-away') 'repos'
} finally {
    $env:PATH = $savedPath
    $env:HKL_CACHE = $savedCache
    $env:HKL_COMMON = $savedCommon
}
if ($script:failed -gt 0) { exit 1 }
exit 0
