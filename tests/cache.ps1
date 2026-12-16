# The cache of checked units: programs of several files that change between checks.
# test.ps1 runs it after the packages; it can run alone too:
#
#   .\tests\cache.ps1 [-Hklc build\hklc.exe]
#
# Every directory in tests\cache is a program in steps: `1`, `2`, ... hold all its
# files as they are at each step, and the first step comes again at the end. At each
# step the program is checked with the cache that the steps before filled, and
# without the cache: both must say the same, and exit as `expect` says. A program
# that is right is also built with HKL_CACHE_VERIFY=1, which checks it anew and with
# the cache three ways and compares the messages and the generated code.
#
# Everything is made in build\cache-tests, with a cache of its own (HKL_CACHE).

param(
    [string]$Hklc = ''
)

$ErrorActionPreference = 'Stop'
$root = Split-Path $PSScriptRoot
if (-not $Hklc) { $Hklc = Join-Path $root 'build\hklc.exe' }
$Hklc = (Resolve-Path $Hklc).Path
$out = Join-Path $root 'build\cache-tests'
$failed = 0

if (Test-Path $out) { Remove-Item -Recurse -Force $out }
New-Item -ItemType Directory -Force $out | Out-Null
$savedCache = $env:HKL_CACHE
$savedNoCache = $env:HKL_NO_CACHE
$savedVerify = $env:HKL_CACHE_VERIFY

# Runs the compiler in a directory; gives its exit code and all it said.
function Invoke-Hklc([string]$Dir, [string[]]$Words) {
    $said = Join-Path $out 'said.txt'
    Push-Location $Dir
    try {
        cmd /c "`"$Hklc`" $($Words -join ' ') > `"$said`" 2>&1"
        $code = $LASTEXITCODE
    } finally {
        Pop-Location
    }
    return [pscustomobject]@{ code = $code; said = [IO.File]::ReadAllText($said) }
}

try {
    foreach ($program in Get-ChildItem (Join-Path $root 'tests\cache') -Directory | Sort-Object Name) {
        $name = $program.Name
        $work = Join-Path $out $name
        New-Item -ItemType Directory -Force $work | Out-Null
        $env:HKL_CACHE = Join-Path $out "$name-cache"
        $steps = @(Get-ChildItem $program.FullName -Directory | Sort-Object { [int]$_.Name } | ForEach-Object { $_.Name })
        $steps += $steps[0]
        $expected = @((Get-Content (Join-Path $program.FullName 'expect') -Raw).Trim() -split '\s+')
        $wrong = ''
        for ($i = 0; $i -lt $steps.Count -and -not $wrong; $i++) {
            $step = $steps[$i]
            Get-ChildItem $work -Filter *.hkl | Remove-Item -Force
            Copy-Item (Join-Path $program.FullName "$step\*") $work
            $env:HKL_NO_CACHE = ''
            $env:HKL_CACHE_VERIFY = ''
            $cached = Invoke-Hklc $work @('check', 'main.hkl')
            $env:HKL_NO_CACHE = '1'
            $anew = Invoke-Hklc $work @('check', 'main.hkl')
            $env:HKL_NO_CACHE = ''
            if ($cached.code -ne $anew.code -or $cached.said -ne $anew.said) {
                $wrong = "step $step checked with the cache says something else than without it:`n$($cached.said)`n---`n$($anew.said)"
            } elseif ("$($cached.code)" -ne $expected[$i]) {
                $wrong = "step $step exits with $($cached.code), not $($expected[$i]):`n$($cached.said)"
            } elseif ($cached.code -eq 0) {
                $env:HKL_CACHE_VERIFY = '1'
                $built = Invoke-Hklc $work @('build', 'main.hkl', '-o', 'program.exe')
                $env:HKL_CACHE_VERIFY = ''
                if ($built.code -ne 0) {
                    $wrong = "step $step does not build with HKL_CACHE_VERIFY=1:`n$($built.said)"
                }
            }
        }
        if ($wrong) {
            Write-Host "FAILED cache: $name, $wrong"
            $failed += 1
        } else {
            Write-Host "ok cache: $name"
        }
    }
} finally {
    $env:HKL_CACHE = $savedCache
    $env:HKL_NO_CACHE = $savedNoCache
    $env:HKL_CACHE_VERIFY = $savedVerify
}
if ($failed -gt 0) { exit 1 }
