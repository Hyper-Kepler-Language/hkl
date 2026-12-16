# Fuzzes the borrow checker (tests\fuzz): writes programs that try to get past it,
# and builds and runs with AddressSanitizer every one that `hklc check` accepts.
#
#   .\tests\fuzz.ps1                              500 programs, from seed 1
#   .\tests\fuzz.ps1 --count 5000 --seed 77       other programs, more of them
#   .\tests\fuzz.ps1 --show 1234                  the program of one seed
#   .\tests\fuzz.ps1 --mutate tests\cases         changed test programs instead
#
# The words are those of tests\fuzz\main.hkl. What it finds goes to build\fuzz; the
# exit code is 1 if it found anything. It builds the compiler first if
# build\hklc.exe is not there (see bootstrap.ps1).

$ErrorActionPreference = 'Stop'
$root = Split-Path -Parent $PSScriptRoot
$hklc = Join-Path $root 'build\hklc.exe'
if (-not (Test-Path $hklc)) {
    & (Join-Path $root 'bootstrap.ps1')
}

Push-Location $root
try {
    # The compiler and the fuzzer say how far they got on their error output. Windows
    # PowerShell 5.1 makes each such line an error when that output is redirected, as
    # it is in CI, and 'Stop' would end the script there: the exit codes say what
    # matters.
    $ErrorActionPreference = 'Continue'
    $fuzz = Join-Path $root 'build\fuzz.exe'
    & $hklc build tests\fuzz\main.hkl -o $fuzz
    if ($LASTEXITCODE -ne 0) { throw 'the fuzzer does not build' }
    $words = @($args)
    if ($words.Count -eq 0) { $words = @('--count', '500', '--seed', '1') }
    & $fuzz $hklc @words
    exit $LASTEXITCODE
} finally {
    Pop-Location
}
