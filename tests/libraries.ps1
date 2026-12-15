# Builds libraries with hklc and uses them, the way programs of other languages and
# of hkl do. test.ps1 runs it after the cases; it can run alone too:
#
#   .\tests\libraries.ps1 [-Hklc build\hklc.exe]
#
# - `mathlib` (tests\libraries\mathlib), a dynamic library, and the same source as a
#   static one: a C program calls both through the header hklc writes.
# - `first` and `second`, two static libraries with the same names inside, in one
#   C program: they do not clash.
# - an hkl program that loads `mathlib` and a library written in C with `std::library`.
# - an hkl program linked with `first` and `mathlib` through `[link]` in hkl.toml.
# - `mathlib` and the two hkl programs again, built with `--release`.
#
# What each program prints is compared with the `.expect` file of the same name.
# Everything is built into build\libraries.

param(
    [string]$Hklc = ''
)

$ErrorActionPreference = 'Stop'
$root = Split-Path $PSScriptRoot
if (-not $Hklc) { $Hklc = Join-Path $root 'build\hklc.exe' }
$here = Join-Path $root 'tests\libraries'
$out = Join-Path $root 'build\libraries'
$static = Join-Path $out 'static'
$cc = @(if ($env:HKL_CC) { $env:HKL_CC -split '\s+' | Where-Object { $_ } } else { 'clang' })
$script:failed = 0

if (Test-Path $out) { Remove-Item -Recurse -Force $out }
New-Item -ItemType Directory -Force $out, (Join-Path $static 'mathlib') | Out-Null

function Invoke-Step([string]$What, [scriptblock]$Run) {
    & $Run | Out-Host
    if ($LASTEXITCODE -ne 0) {
        Write-Host "FAILED libraries: $What (exit code $LASTEXITCODE)"
        $script:failed += 1
        return $false
    }
    return $true
}

function Invoke-C([string[]]$Words) {
    $first = $cc[0]
    $rest = @()
    if ($cc.Count -gt 1) { $rest = $cc[1..($cc.Count - 1)] }
    & $first @rest -w @Words
}

# Runs a program and compares what it prints with `name.expect`.
function Test-Output([string]$Name, [string]$Label, [string]$Program, [string[]]$Arguments) {
    $env:HKL_LEAK_CHECK = '1'
    # What goes to the error output differs from one system to the next; it is not compared.
    $ErrorActionPreference = 'Continue'
    $lines = & $Program @Arguments 2>$null
    $code = $LASTEXITCODE
    Remove-Item Env:HKL_LEAK_CHECK
    $actual = (($lines | ForEach-Object { $_ }) -join "`n") + "`n"
    $expected = (Get-Content -Raw (Join-Path $here "$Name.expect")) -replace "`r", ''
    if ($code -ne 0 -or $actual -ne $expected) {
        Write-Host "FAILED libraries: $Label ended with exit code $code and printed:"
        Write-Host $actual
        $script:failed += 1
    } else {
        Write-Host "ok libraries: $Label"
    }
}

Push-Location $root
try {
    # The libraries.
    $built = Invoke-Step 'mathlib, dynamic' { & $Hklc build tests\libraries\mathlib\lib.hkl -o (Join-Path $out 'mathlib.dll') --header }
    Copy-Item (Join-Path $here 'mathlib\lib.hkl') (Join-Path $static 'mathlib\lib.hkl')
    Set-Content -Encoding ascii (Join-Path $static 'mathlib\hkl.toml') "[package]`nname = `"mathlib`"`nlibrary = `"static`""
    $built = (Invoke-Step 'mathlib, static' { & $Hklc build (Join-Path $static 'mathlib\lib.hkl') -o (Join-Path $static 'mathlib.lib') --header }) -and $built
    foreach ($name in 'first', 'second') {
        $built = (Invoke-Step "$name, static" { & $Hklc build "tests\libraries\$name\lib.hkl" -o (Join-Path $out "$name.lib") --header }) -and $built
    }
    $built = (Invoke-Step 'c_counter, written in C' { Invoke-C @('-shared', (Join-Path $here 'c_counter.c'), '-o', (Join-Path $out 'c_counter.dll')) }) -and $built
    if (-not $built) { exit 1 }

    # C programs.
    $program = Join-Path $out 'use_mathlib.exe'
    if (Invoke-Step 'use_mathlib.c with the dynamic library' { Invoke-C @((Join-Path $here 'use_mathlib.c'), "-I$out", (Join-Path $out 'mathlib.lib'), '-o', $program) }) {
        Test-Output 'use_mathlib' 'use_mathlib.c with the dynamic library' $program @()
    }
    $program = Join-Path $out 'use_mathlib_static.exe'
    if (Invoke-Step 'use_mathlib.c with the static library' { Invoke-C @((Join-Path $here 'use_mathlib.c'), "-I$static", (Join-Path $static 'mathlib.lib'), '-o', $program) }) {
        Test-Output 'use_mathlib' 'use_mathlib.c with the static library' $program @()
    }
    $program = Join-Path $out 'two_static.exe'
    if (Invoke-Step 'two_static.c' { Invoke-C @((Join-Path $here 'two_static.c'), "-I$out", (Join-Path $out 'first.lib'), (Join-Path $out 'second.lib'), '-o', $program) }) {
        Test-Output 'two_static' 'two_static.c with first and second' $program @()
    }

    # hkl programs.
    $program = Join-Path $out 'loader.exe'
    if (Invoke-Step 'loader' { & $Hklc build tests\libraries\loader\main.hkl -o $program }) {
        Test-Output 'loader' 'loader, with std::library' $program @((Join-Path $out 'mathlib.dll'), (Join-Path $out 'c_counter.dll'))
    }
    $program = Join-Path $out 'linker.exe'
    if (Invoke-Step 'linker' { & $Hklc build tests\libraries\linker\main.hkl -o $program }) {
        Test-Output 'linker' 'linker, with [link]' $program @()
    }

    # The same with --release: the libraries, and the programs, whose units are
    # compiled on their own and optimised together when they are linked.
    $release = Join-Path $out 'release'
    $release_static = Join-Path $release 'static'
    New-Item -ItemType Directory -Force $release_static | Out-Null
    $program = Join-Path $release 'use_mathlib.exe'
    if ((Invoke-Step 'mathlib, dynamic, --release' { & $Hklc build tests\libraries\mathlib\lib.hkl --release -o (Join-Path $release 'mathlib.dll') --header }) -and
        (Invoke-Step 'use_mathlib.c with the dynamic library built with --release' { Invoke-C @((Join-Path $here 'use_mathlib.c'), "-I$release", (Join-Path $release 'mathlib.lib'), '-o', $program) })) {
        Test-Output 'use_mathlib' 'use_mathlib.c with the dynamic library built with --release' $program @()
    }
    $program = Join-Path $release_static 'use_mathlib.exe'
    if ((Invoke-Step 'mathlib, static, --release' { & $Hklc build (Join-Path $static 'mathlib\lib.hkl') --release -o (Join-Path $release_static 'mathlib.lib') --header }) -and
        (Invoke-Step 'use_mathlib.c with the static library built with --release' { Invoke-C @((Join-Path $here 'use_mathlib.c'), "-I$release_static", (Join-Path $release_static 'mathlib.lib'), '-o', $program) })) {
        Test-Output 'use_mathlib' 'use_mathlib.c with the static library built with --release' $program @()
    }
    $program = Join-Path $out 'loader-release.exe'
    if (Invoke-Step 'loader, --release' { & $Hklc build tests\libraries\loader\main.hkl --release -o $program }) {
        Test-Output 'loader' 'loader, with std::library, built with --release' $program @((Join-Path $out 'mathlib.dll'), (Join-Path $out 'c_counter.dll'))
    }
    $program = Join-Path $out 'linker-release.exe'
    if (Invoke-Step 'linker, --release' { & $Hklc build tests\libraries\linker\main.hkl --release -o $program }) {
        Test-Output 'linker' 'linker, with [link], built with --release' $program @()
    }
} finally {
    Pop-Location
}
if ($script:failed -gt 0) { exit 1 }
exit 0
