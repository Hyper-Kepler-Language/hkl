# The files of a module for one target, chosen with `--target`. test.ps1 runs it after
# bind; it can run alone too:
#
#   .\tests\targets.ps1 [-Hklc build\hklc.exe]
#
# tests\targets\app depends on tests\targets\zlibish, whose `raw` has a file for
# windows-x64, linux-x64 and macos, and one for windows-arm64 with a mistake in it.
# Nothing is run, so every target can be asked for on every machine:
# - `ir --target` takes raw.linux-x64.hkl, raw.windows-x64.hkl, and raw.macos.hkl for
#   both processors of macOS;
# - for linux-arm64, and for `--target linux`, which names no processor, no file fits:
#   an error that names the module, the target and the files there are;
# - with one cache, a check for linux-x64 is fine, one for windows-arm64 finds the
#   mistake in its file, and the next for linux-x64 is fine again;
# - `doc --target` writes the page of `raw` from the file for that target.
#
# tests\targets\when imports `console` under `when windows` and `terminal` under
# `else`, and has a mistake under `when linux`:
# - a check for windows-x64 or macos-arm64 is fine, one for linux-x64 finds it;
# - `check --all-targets` checks for all six targets, puts the target in front of
#   what it reports and fails for linux-x64 and linux-arm64 only; the same again with
#   one cache says the same, and a check for windows-x64 with that cache is fine;
# - `check --all-targets` of tests\targets\app fails for windows-arm64 and
#   linux-arm64, which have no fitting file or a mistake in it;
# - every branch of tests\cases\when_blocks.hkl is fine for every target;
# - tests\targets\cnames declares `write` of C as std does on Windows and not as it
#   does elsewhere: a check for windows-x64 is fine, `check --all-targets` fails for
#   the four targets of Linux and macOS with the message that names both;
# - `--all-targets` is only for `check`, and not with `--target`.
#
# Everything is written into build\targets.

param(
    [string]$Hklc = ''
)

$ErrorActionPreference = 'Stop'
$root = Split-Path $PSScriptRoot
if (-not $Hklc) { $Hklc = Join-Path $root 'build\hklc.exe' }
$out = Join-Path $root 'build\targets'
$app = 'tests/targets/app/main.hkl'
$script:failed = 0

if (Test-Path $out) { Remove-Item -Recurse -Force $out }
New-Item -ItemType Directory -Force $out | Out-Null

function Report([string]$Label, [bool]$Fine, [string]$Said) {
    if ($Fine) {
        Write-Host "ok targets: $Label"
    } else {
        Write-Host "FAILED targets: $Label"
        if ($Said) { Write-Host $Said }
        $script:failed += 1
    }
}

# Runs the compiler; gives its exit code and all it said.
function Invoke-Hklc([string[]]$Words) {
    $said = Join-Path $out 'said.txt'
    cmd /c "`"$Hklc`" $($Words -join ' ') > `"$said`" 2>&1"
    $code = $LASTEXITCODE
    return [pscustomobject]@{ code = $code; said = ([IO.File]::ReadAllText($said) -replace "`r", '') }
}

$savedCache = $env:HKL_CACHE
Push-Location $root
try {
    $ErrorActionPreference = 'Continue'
    foreach ($pair in @(
            @('x86_64-linux-gnu', 'linux-x64'),
            @('x86_64-windows-msvc', 'windows-x64'),
            @('aarch64-apple-macos', 'macos'),
            @('x86_64-apple-macos', 'macos'))) {
        $r = Invoke-Hklc @('ir', '--target', $pair[0], $app)
        Report "--target $($pair[0]) takes raw.$($pair[1]).hkl" ($r.code -eq 0 -and $r.said.Contains("c`"raw for $($pair[1])\00`"")) ''
    }

    $r = Invoke-Hklc @('check', '--target', 'aarch64-linux-gnu', $app)
    $wanted = '../zlibish/lib.hkl:3:1: error: the module `raw` of the package `zlibish` has no file for linux-arm64: there are `raw.linux-x64.hkl`, `raw.macos.hkl`, `raw.windows-arm64.hkl` and `raw.windows-x64.hkl`; `hklc bind --target aarch64-linux-gnu` makes one'
    Report 'no file for linux-arm64 is an error' ($r.code -eq 1 -and $r.said.StartsWith($wanted)) $r.said

    $r = Invoke-Hklc @('check', '--target', 'linux', $app)
    $wanted = '../zlibish/lib.hkl:3:1: error: the module `raw` of the package `zlibish` has no file for linux: there are `raw.linux-x64.hkl`, `raw.macos.hkl`, `raw.windows-arm64.hkl` and `raw.windows-x64.hkl`; add `raw.linux.hkl` or `raw.hkl`'
    Report '--target linux names no processor: raw.linux-x64.hkl does not fit' ($r.code -eq 1 -and $r.said.StartsWith($wanted)) $r.said

    $env:HKL_CACHE = Join-Path $out 'cache'
    $first = Invoke-Hklc @('check', '--target', 'x86_64-linux-gnu', $app)
    $arm = Invoke-Hklc @('check', '--target', 'aarch64-windows-msvc', $app)
    $again = Invoke-Hklc @('check', '--target', 'x86_64-linux-gnu', $app)
    $mistake = '../zlibish/raw.windows-arm64.hkl:5:12: error: expected `str`, found `whole number`'
    Report 'a file for another target is not checked' ($first.code -eq 0) $first.said
    Report 'with the same cache, the file for windows-arm64 is checked for it' ($arm.code -eq 1 -and $arm.said.StartsWith($mistake)) $arm.said
    Report 'and the check for linux-x64 is fine again' ($again.code -eq 0) $again.said
    if ($null -eq $savedCache) { Remove-Item Env:HKL_CACHE } else { $env:HKL_CACHE = $savedCache }

    $when = 'tests/targets/when/main.hkl'
    $r = Invoke-Hklc @('check', '--target', 'x86_64-windows-msvc', $when)
    Report 'when: the branches for windows-x64 are fine' ($r.code -eq 0) $r.said
    $r = Invoke-Hklc @('check', '--target', 'aarch64-apple-macos', $when)
    Report 'when: the branches for macos-arm64 are fine' ($r.code -eq 0) $r.said
    $mistake = 'tests/targets/when/main.hkl:15:25: error: this value is not a `int`'
    $r = Invoke-Hklc @('check', '--target', 'x86_64-linux-gnu', $when)
    Report 'when: the branch for linux has a mistake' ($r.code -eq 1 -and $r.said.StartsWith($mistake)) $r.said
    $env:HKL_CACHE = Join-Path $out 'cache-when'
    $all = Invoke-Hklc @('check', '--all-targets', $when)
    $fine = $all.code -eq 1 -and $all.said.Contains("for linux-x64: $mistake") -and $all.said.Contains("for linux-arm64: $mistake") -and $all.said.Contains('tests/targets/when/main.hkl fails for 2 of the 6 targets: linux-x64 and linux-arm64')
    foreach ($ok in @('windows-x64', 'windows-arm64', 'macos-x64', 'macos-arm64')) {
        $fine = $fine -and $all.said.Contains("for ${ok}: tests/targets/when/main.hkl: ok, 2 declarations") -and -not $all.said.Contains("for ${ok}: $mistake")
    }
    Report 'when: check --all-targets finds the mistake for linux-x64 and linux-arm64 only' $fine $all.said
    $again = Invoke-Hklc @('check', '--all-targets', $when)
    Report 'when: with the same cache it says the same again' ($again.code -eq 1 -and $again.said -eq $all.said) $again.said
    $r = Invoke-Hklc @('check', '--target', 'x86_64-windows-msvc', $when)
    Report 'when: and a check for windows-x64 with that cache is fine' ($r.code -eq 0) $r.said
    if ($null -eq $savedCache) { Remove-Item Env:HKL_CACHE } else { $env:HKL_CACHE = $savedCache }
    $r = Invoke-Hklc @('check', '--all-targets', $app)
    Report 'check --all-targets of app fails for windows-arm64 and linux-arm64' ($r.code -eq 1 -and $r.said.Contains('tests/targets/app/main.hkl fails for 2 of the 6 targets: windows-arm64 and linux-arm64')) $r.said
    $r = Invoke-Hklc @('check', '--all-targets', 'tests/cases/when_blocks.hkl')
    Report 'every branch of tests/cases/when_blocks.hkl is fine for every target' ($r.code -eq 0 -and ([regex]::Matches($r.said, ': ok, ')).Count -eq 6) $r.said
    $cnames = 'tests/targets/cnames/main.hkl'
    $r = Invoke-Hklc @('check', '--target', 'x86_64-windows-msvc', $cnames)
    Report 'cnames: `write` declared as on Windows is fine for windows-x64' ($r.code -eq 0) $r.said
    $r = Invoke-Hklc @('check', '--all-targets', $cnames)
    $mistake = 'tests/targets/cnames/main.hkl:6:5: error: the C function `write` is declared twice with other types: here it gives `int32`, in std/builtin.hkl:'
    $fine = $r.code -eq 1 -and $r.said.Contains('tests/targets/cnames/main.hkl fails for 4 of the 6 targets: linux-x64, linux-arm64, macos-x64 and macos-arm64')
    foreach ($name in @('linux-x64', 'linux-arm64', 'macos-x64', 'macos-arm64')) {
        if (-not $r.said.Contains("for ${name}: $mistake")) { $fine = $false }
    }
    Report 'cnames: check --all-targets finds the other `write` for Linux and macOS' $fine $r.said
    $r = Invoke-Hklc @('check', '--all-targets', '--target', 'x86_64-linux-gnu', $when)
    Report '--all-targets is not given with --target' ($r.code -eq 2) $r.said
    $r = Invoke-Hklc @('build', '--all-targets', $when)
    Report '--all-targets is only for check' ($r.code -eq 2) $r.said

    $docs = Join-Path $out 'doc'
    $r = Invoke-Hklc @('doc', 'tests/targets/zlibish', '-o', $docs, '--target', 'x86_64-linux-gnu')
    $index = if (Test-Path (Join-Path $docs 'index.md')) { (Get-Content -Raw (Join-Path $docs 'index.md')) -replace "`r", '' } else { '' }
    $pages = @(Get-ChildItem $docs -Filter *.md | ForEach-Object { $_.Name } | Sort-Object) -join ' '
    Report 'doc --target writes the page of raw from raw.linux-x64.hkl' ($r.code -eq 0 -and $index.Contains('- [raw](raw.md): The raw layer of `zlibish` for linux-x64.') -and $pages -eq 'index.md lib.md raw.md') "$($r.said)$index$pages"
} finally {
    if ($null -eq $savedCache) { Remove-Item Env:HKL_CACHE -ErrorAction SilentlyContinue } else { $env:HKL_CACHE = $savedCache }
    Pop-Location
}
if ($script:failed -gt 0) { exit 1 }
exit 0
