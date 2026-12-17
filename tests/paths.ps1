# Paths that are not ASCII: a program in a directory whose name is not ASCII, with a
# module beside it and a file it embeds whose name is not ASCII either, built with
# the cache and the temporary files in such directories too. test.ps1 runs it after
# the cache of checked units; it can run alone too:
#
#   .\tests\paths.ps1 [-Hklc build\hklc.exe]
#
# Everything is made in build\paths-tests. The program (tests\paths) says
# "paths: ok" when what it got is what was written. Windows PowerShell reads a script
# without a byte order mark in the code page of the system, so the names that are not
# ASCII are made from their characters here.

param(
    [string]$Hklc = ''
)

$ErrorActionPreference = 'Stop'
$root = Split-Path $PSScriptRoot
if (-not $Hklc) { $Hklc = Join-Path $root 'build\hklc.exe' }
$Hklc = (Resolve-Path $Hklc).Path
$out = Join-Path $root 'build\paths-tests'
$failed = 0

# a-umlaut, o-umlaut, u-umlaut, sharp s; and the two characters of "Japan".
$ae = [char]0x00E4
$oe = [char]0x00F6
$ue = [char]0x00FC
$ss = [char]0x00DF
$japan = "$([char]0x65E5)$([char]0x672C)"

if (Test-Path $out) { Remove-Item -Recurse -Force $out }
$project = Join-Path $out "projekt_${ae}_$japan"
$temp = Join-Path $out "temp_${oe}_$japan"
New-Item -ItemType Directory -Force $project | Out-Null
New-Item -ItemType Directory -Force $temp | Out-Null
Copy-Item (Join-Path $root 'tests\paths\main.hkl') $project
Copy-Item (Join-Path $root 'tests\paths\teile.hkl') $project
Copy-Item (Join-Path $root 'tests\paths\groesse.txt') (Join-Path $project "gr${oe}${ss}e.txt")

$saved = @{ HKL_CACHE = $env:HKL_CACHE; HKL_NO_CACHE = $env:HKL_NO_CACHE; TEMP = $env:TEMP; TMP = $env:TMP }
$cache = Join-Path $out "cache_${ue}_$japan"
$env:HKL_CACHE = $cache
$env:HKL_NO_CACHE = ''
$env:TEMP = $temp
$env:TMP = $temp
$program = Join-Path $project "pr${ue}fung.exe"
$programDebug = Join-Path $project "pr${ue}fung-debug.exe"
$programRelease = Join-Path $project 'fertig.exe'

# Runs a step in a directory: its name, then the program and its words. It passes if
# the program ends well and, for a step that runs the program, prints "paths: ok".
# What is said is read as UTF-8, whatever the console takes.
function Invoke-Step([string]$What, [string]$Dir, [string]$Program, [string[]]$Words) {
    $console = [Console]::OutputEncoding
    [Console]::OutputEncoding = [Text.Encoding]::UTF8
    $stopping = $ErrorActionPreference
    $ErrorActionPreference = 'Continue'
    Push-Location $Dir
    try {
        $said = (& $Program @Words 2>&1 | Out-String) -replace "`r", ''
        $code = $LASTEXITCODE
    } finally {
        Pop-Location
        $ErrorActionPreference = $stopping
        [Console]::OutputEncoding = $console
    }
    if ($code -ne 0) {
        Write-Host "FAILED paths: $What (exit code $code):"
        Write-Host $said
        $script:failed = 1
        return
    }
    if ($What -match 'runs' -and $said.Trim() -ne 'paths: ok') {
        Write-Host "FAILED paths: $What says:"
        Write-Host $said
        $script:failed = 1
        return
    }
    Write-Host "ok paths: $What"
}

try {
    $main = Join-Path $project 'main.hkl'
    Invoke-Step 'check, from the root' $root $Hklc @('check', $main)
    Invoke-Step 'build, from the root' $root $Hklc @('build', $main, '-o', $program)
    Invoke-Step 'the program built there runs' $root $program @()
    Invoke-Step 'build --debug' $root $Hklc @('build', '--debug', $main, '-o', $programDebug)
    Invoke-Step 'the program built with --debug runs' $root $programDebug @()
    Invoke-Step 'run, from the directory itself' $project $Hklc @('run', 'main.hkl')
    Invoke-Step 'build --release, from the directory itself' $project $Hklc @('build', '--release', 'main.hkl', '-o', 'fertig.exe')
    Invoke-Step 'the program built with --release runs' $root $programRelease @()
    Invoke-Step 'build, again from the cache' $root $Hklc @('build', $main, '-o', $program)
    Invoke-Step 'the program built from the cache runs' $root $program @()
    if (@(Get-ChildItem $cache -Filter *.obj -ErrorAction SilentlyContinue).Count -eq 0) {
        Write-Host "FAILED paths: the cache in $cache holds no compiled units"
        $failed = 1
    } else {
        Write-Host 'ok paths: the cache holds the compiled units'
    }
    Invoke-Step 'cache lists the cache' $root $Hklc @('cache')
} finally {
    foreach ($name in @($saved.Keys)) {
        if ($saved[$name]) {
            Set-Item "env:$name" $saved[$name]
        } elseif (Test-Path "env:$name") {
            Remove-Item "env:$name"
        }
    }
}

exit $failed
