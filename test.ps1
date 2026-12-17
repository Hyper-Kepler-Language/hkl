# Runs the tests of the compiler.
#
#   .\test.ps1                 all cases in tests\cases, the examples, the files of std,
#                              the libraries, bind, the files for one target, the packages
#                              taken with git, the cache of checked units, paths
#                              that are not ASCII and text on a console
#   .\test.ps1 -Accept         write what the compiler does now to the .expect files
#   .\test.ps1 -Only switch    only the cases whose name contains "switch"
#   .\test.ps1 -Sanitize address   only the cases, every program built with --sanitize address:
#                                  a report of the sanitizer fails the case
#
# It builds the compiler first if build\hklc.exe is not there (see bootstrap.ps1).
# After changing the compiler: .\bootstrap.ps1, then .\test.ps1.

param(
    [switch]$Accept,
    [string]$Sanitize = '',
    [string]$Only = ''
)

$ErrorActionPreference = 'Stop'
$root = $PSScriptRoot
$hklc = Join-Path $root 'build\hklc.exe'
if (-not (Test-Path $hklc)) {
    & (Join-Path $root 'bootstrap.ps1')
}

# Whether the compiler takes what `$Words` asks: only its exit code counts. What it
# says on the error output, an info or a warning included, is no failure; with
# $ErrorActionPreference at 'Stop', Windows PowerShell would stop at the first line
# of it, so here it is 'Continue'.
function Test-Accepted([string[]]$Words) {
    $ErrorActionPreference = 'Continue'
    & $hklc @Words *> $null
    return ($LASTEXITCODE -eq 0)
}

Push-Location $root
try {
    $runner = Join-Path $root 'build\runner.exe'
    & $hklc build tests\runner.hkl -o $runner
    if ($LASTEXITCODE -ne 0) { throw 'the test runner does not build' }

    $arguments = @($hklc)
    if ($Accept) { $arguments += '--accept' }
    if ($Sanitize) { $arguments += @('--sanitize', $Sanitize) }
    if ($Only) { $arguments += $Only }
    & $runner @arguments
    $failed = $LASTEXITCODE -ne 0
    if ($Only -or $Accept -or $Sanitize) {
        if ($failed) { exit 1 }
        return
    }

    # Every example is a program the compiler accepts.
    $examples = Get-ChildItem examples -Recurse -Filter *.hkl | Where-Object { $_.FullName -notmatch '\\build\\' }
    $bad = 0
    foreach ($example in $examples) {
        $path = (Resolve-Path -Relative $example.FullName) -replace '\\', '/' -replace '^\./', ''
        # A file that belongs to a package is checked through the package's main file.
        if ($example.Name -ne 'main.hkl' -and (Test-Path (Join-Path $example.DirectoryName 'hkl.toml'))) { continue }
        if (-not (Test-Accepted @('check', $path))) {
            Write-Host "FAILED example $path"
            $bad += 1
        }
    }
    Write-Host "$($examples.Count - $bad) of $($examples.Count) examples are accepted"

    # The fuzzer of the borrow checker (tests\fuzz.ps1 runs it) is a program too.
    if (-not (Test-Accepted @('check', 'tests\fuzz\main.hkl'))) {
        Write-Host "FAILED tests/fuzz/main.hkl is not accepted"
        $bad += 1
    }

    # Every file of the standard library is accepted, checked as part of it, for every
    # target: the branches of `when` for other systems are checked too.
    foreach ($file in Get-ChildItem std -Filter *.hkl) {
        if (-not (Test-Accepted @('check', '--all-targets', "std/$($file.Name)"))) {
            Write-Host "FAILED std/$($file.Name) is not accepted for every target"
            $bad += 1
        }
    }

    # A program that uses what std asks of the system (arguments, environment, files,
    # processes) links when it is built with --debug as well: nothing optimizes away
    # the functions of other systems there, so each must be declared only under `when`
    # for its system.
    $stopping = $ErrorActionPreference
    $ErrorActionPreference = 'Continue'
    $said = & $hklc build --debug tests\cases\system_unicode.hkl -o build\system-debug.exe 2>&1 | Out-String
    $built = $LASTEXITCODE -eq 0
    $ErrorActionPreference = $stopping
    if (-not $built) {
        Write-Host "FAILED tests/cases/system_unicode.hkl does not build with --debug:"
        Write-Host $said
        $bad += 1
    }

    # What `hklc expand` prints of the cases in tests\expand: the program as its
    # annotations build it.
    foreach ($expect in Get-ChildItem tests\expand -Filter *.expect) {
        $name = $expect.BaseName
        $case = if (Test-Path "tests\cases\$name.hkl") { "tests/cases/$name.hkl" } else { "tests/cases/$name/main.hkl" }
        $wanted = [System.IO.File]::ReadAllText($expect.FullName) -replace "`r", ''
        # What it says on the error output, warnings of the annotations, is not compared.
        $stopping = $ErrorActionPreference
        $ErrorActionPreference = 'Continue'
        $found = (& $hklc expand $case 2> $null | Out-String) -replace "`r", ''
        $ErrorActionPreference = $stopping
        if ($found -ne $wanted) {
            Write-Host "FAILED hklc expand $case does not print what tests/expand/$name.expect says"
            $bad += 1
        }
    }

    # The text that `hklc expand` prints is a program that does the same. In this case the
    # annotations, which are still in the text, change nothing more.
    $stopping = $ErrorActionPreference
    $ErrorActionPreference = 'Continue'
    $written = (& $hklc run tests\cases\annotate_one_line.hkl 2>&1 | Out-String)
    $text = (& $hklc expand tests\cases\annotate_one_line.hkl 2> $null | Out-String)
    [System.IO.File]::WriteAllText((Join-Path $root 'build\expanded.hkl'), $text)
    $expanded = (& $hklc run build\expanded.hkl 2>&1 | Out-String)
    $ran = $LASTEXITCODE -eq 0
    $ErrorActionPreference = $stopping
    if (-not $ran -or $expanded -ne $written) {
        Write-Host "FAILED what hklc expand prints of tests/cases/annotate_one_line.hkl does not do the same:"
        Write-Host $expanded
        $bad += 1
    }

    # Libraries built by the compiler, used from C and from hkl (tests\libraries.ps1).
    & (Join-Path $root 'tests\libraries.ps1') -Hklc $hklc
    $libraries = $LASTEXITCODE -ne 0

    # A package made from a C header with `hklc bind` (tests\bind.ps1).
    & (Join-Path $root 'tests\bind.ps1') -Hklc $hklc
    $bind = $LASTEXITCODE -ne 0

    # The files of a module for one target, chosen with --target (tests\targets.ps1).
    & (Join-Path $root 'tests\targets.ps1') -Hklc $hklc
    $targets = $LASTEXITCODE -ne 0

    # Packages taken with git, from repositories made for the test (tests\packages.ps1).
    & (Join-Path $root 'tests\packages.ps1') -Hklc $hklc
    $packages = $LASTEXITCODE -ne 0

    # The cache of checked units, with programs that change between checks (tests\cache.ps1).
    & (Join-Path $root 'tests\cache.ps1') -Hklc $hklc
    $cache = $LASTEXITCODE -ne 0

    # A program in a directory whose name is not ASCII, with the cache and the
    # temporary files in such directories too (tests\paths.ps1).
    & (Join-Path $root 'tests\paths.ps1') -Hklc $hklc
    $paths = $LASTEXITCODE -ne 0

    # What a console shows, and what is typed into one, whose code page is not UTF-8
    # (tests\console.ps1).
    & (Join-Path $root 'tests\console.ps1') -Hklc $hklc
    $console = $LASTEXITCODE -ne 0

    if ($failed -or $bad -gt 0 -or $libraries -or $bind -or $targets -or $packages -or $cache -or $paths -or $console) { exit 1 }
} finally {
    Pop-Location
}
