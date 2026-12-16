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
