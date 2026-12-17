# Makes a package of hkl from a C header with `hklc bind` and uses it. test.ps1 runs
# it after the libraries; it can run alone too:
#
#   .\tests\bind.ps1 [-Hklc build\hklc.exe]
#
# - binds tests\bind\mapping\mapping.h, which has one of every kind of declaration,
#   with `--check`: every struct is laid out by hkl as C lays it out.
# - compares raw.hkl, from its types on, with raw-windows.expect.
# - builds tests\bind\mapping\app, which calls the functions of mapping.c through the
#   package, and compares what it prints with app.expect.
# - binds again over a lib.hkl of its own: lib.hkl stays as it is, raw.hkl is made
#   anew and is the same (but for its head, which has the command line).
# - binds for another target with `--target x86_64-linux-gnu`: raw.linux-x64.hkl, the
#   same as raw-linux.expect, beside raw.hkl, and taken for that target only. Its
#   enums are those of raw.hkl: the same types and constants on every system.
# - a header that is not there, and a name that cannot be a package, are refused.
#
# Everything is written into build\bind.

param(
    [string]$Hklc = ''
)

$ErrorActionPreference = 'Stop'
$root = Split-Path $PSScriptRoot
if (-not $Hklc) { $Hklc = Join-Path $root 'build\hklc.exe' }
$here = Join-Path $root 'tests\bind'
$out = Join-Path $root 'build\bind'
$package = Join-Path $out 'mapping'
$script:failed = 0

if (Test-Path $out) { Remove-Item -Recurse -Force $out }
New-Item -ItemType Directory -Force $out | Out-Null

function Report([string]$Label, [bool]$Fine, [string]$Said) {
    if ($Fine) {
        Write-Host "ok bind: $Label"
    } else {
        Write-Host "FAILED bind: $Label"
        if ($Said) { Write-Host $Said }
        $script:failed += 1
    }
}

# raw.hkl from its types on: the head says which clang made it, and where.
function Get-Body([string]$Path) {
    $text = (Get-Content -Raw $Path) -replace "`r", ''
    $at = $text.IndexOf('// ----- types -----')
    if ($at -lt 0) { return $text }
    return $text.Substring($at)
}

# The enums of a raw file: the alias of each type that constants have, and the
# constants. They are the same for every system (C leaves only their sign to the
# compiler, and bind writes one for all).
function Get-Enums([string]$Path) {
    $lines = ((Get-Content -Raw $Path) -replace "`r", '') -split "`n"
    $constants = @($lines | Where-Object { $_ -match '^public const [A-Z]' })
    $names = @($constants | ForEach-Object { ($_ -split ' ')[2] } | Sort-Object -Unique -CaseSensitive)
    $aliases = foreach ($name in $names) { $lines | Where-Object { $_.StartsWith("public type $name = ") } }
    return (@($aliases) + $constants) -join "`n"
}

Push-Location $root
try {
    $ErrorActionPreference = 'Continue'
    $said = & $Hklc bind tests\bind\mapping\mapping.h -o $package --check 2>&1 | Out-String
    Report 'mapping.h, with --check' ($LASTEXITCODE -eq 0) $said
    $raw = Join-Path $package 'raw.hkl'
    if (-not (Test-Path $raw)) { exit 1 }

    $expected = (Get-Content -Raw (Join-Path $here 'mapping\raw-windows.expect')) -replace "`r", ''
    $body = Get-Body $raw
    Report 'raw.hkl is as expected' ($body -eq $expected) ''
    if ($body -ne $expected) {
        Set-Content -NoNewline -Encoding utf8 (Join-Path $out 'raw-windows.actual') $body
        Write-Host "  what was made is in build\bind\raw-windows.actual"
    }

    $program = Join-Path $out 'app.exe'
    $said = & $Hklc build tests\bind\mapping\app\main.hkl -o $program 2>&1 | Out-String
    $built = $LASTEXITCODE -eq 0
    Report 'app builds with the package' $built $said
    if ($built) {
        $env:HKL_LEAK_CHECK = '1'
        $lines = & $program 2>$null
        $code = $LASTEXITCODE
        Remove-Item Env:HKL_LEAK_CHECK
        $actual = (($lines | ForEach-Object { $_ }) -join "`n") + "`n"
        $expected = (Get-Content -Raw (Join-Path $here 'mapping\app.expect')) -replace "`r", ''
        Report 'app calls mapping.c' ($code -eq 0 -and $actual -eq $expected) $actual
    }

    # A lib.hkl of its own is kept; raw.hkl is made the same again.
    $lib = Join-Path $package 'lib.hkl'
    $mine = "// The safe layer, written by hand.`n`nimport raw;`n`npublic int32 doubled(copy int32 x) {`n    return unsafe { camelCase(copy x); };`n}`n"
    [System.IO.File]::WriteAllText($lib, $mine)
    $before = Get-Body $raw
    $said = & $Hklc bind tests\bind\mapping\mapping.h -o $package 2>&1 | Out-String
    $again = $LASTEXITCODE -eq 0
    $kept = [System.IO.File]::ReadAllText($lib) -eq $mine
    $same = (Get-Body $raw) -eq $before
    Report 'binding again keeps lib.hkl and makes the same raw.hkl' ($again -and $kept -and $same) $said
    $said = & $Hklc check $lib 2>&1 | Out-String
    Report 'the lib.hkl of its own is accepted' ($LASTEXITCODE -eq 0) $said

    # For another target: raw.linux-x64.hkl beside raw.hkl, made as on Linux, which
    # `import raw;` takes when the package is built for linux-x64.
    $before = Get-Body $raw
    $said = & $Hklc bind tests\bind\mapping\mapping.h --target x86_64-linux-gnu -o $package 2>&1 | Out-String
    $other = Join-Path $package 'raw.linux-x64.hkl'
    $made = ($LASTEXITCODE -eq 0) -and (Test-Path $other)
    Report 'with --target, bind writes raw.linux-x64.hkl' $made $said
    if ($made) {
        $expected = (Get-Content -Raw (Join-Path $here 'mapping\raw-linux.expect')) -replace "`r", ''
        $head = (Get-Content -Raw $other) -replace "`r", ''
        $kept = ([System.IO.File]::ReadAllText($lib) -eq $mine) -and ((Get-Body $raw) -eq $before)
        Report 'raw.linux-x64.hkl is as on Linux, and raw.hkl and lib.hkl stay' ((Get-Body $other) -eq $expected -and $kept -and ($head -replace '\s*\n// ', ' ').Contains('So it is raw.linux-x64.hkl')) ''
        $mine_enums = Get-Enums $raw
        $other_enums = Get-Enums $other
        Report 'the enums of raw.hkl and raw.linux-x64.hkl are the same' ($mine_enums.Length -gt 0 -and $mine_enums -ceq $other_enums) ''
        $said = & $Hklc linked --target x86_64-linux-gnu $lib 2>&1 | Out-String
        Report 'built for linux-x64, the package takes raw.linux-x64.hkl' ($said -match 'file \d+ raw\.linux-x64\.hkl' -and $said -notmatch 'file \d+ raw\.hkl') ''
        $said = & $Hklc check --target x86_64-linux-gnu $lib 2>&1 | Out-String
        Report 'the package is accepted for linux-x64' ($LASTEXITCODE -eq 0) $said
        $said = & $Hklc linked $lib 2>&1 | Out-String
        Report 'built for this machine, it still takes raw.hkl' ($said -match 'file \d+ raw\.hkl') ''
    }

    # `--check` with a `--target` that names this machine checks, and writes the file
    # of that target; with one for another system it is refused.
    $hereTarget = if ($env:PROCESSOR_ARCHITECTURE -eq 'ARM64') { 'aarch64-pc-windows-msvc' } else { 'x86_64-pc-windows-msvc' }
    $hereFile = if ($env:PROCESSOR_ARCHITECTURE -eq 'ARM64') { 'raw.windows-arm64.hkl' } else { 'raw.windows-x64.hkl' }
    $said = & $Hklc bind tests\bind\mapping\mapping.h --target $hereTarget --check -o $package 2>&1 | Out-String
    Report "--check with --target $hereTarget, this machine, checks and writes $hereFile" (($LASTEXITCODE -eq 0) -and (Test-Path (Join-Path $package $hereFile))) $said
    $said = & $Hklc bind tests\bind\mapping\mapping.h --target x86_64-linux-gnu --check -o $package 2>&1 | Out-String
    Report '--check with --target for another system is refused' (($LASTEXITCODE -eq 2) -and $said.Contains('names another one')) $said

    & $Hklc bind tests\bind\no_such_header.h -o (Join-Path $out 'none') *> $null
    Report 'a header that is not there is refused' ($LASTEXITCODE -eq 1) ''
    & $Hklc bind tests\bind\mapping\mapping.h --name Mapping -o (Join-Path $out 'none') *> $null
    Report 'a name that cannot be a package is refused' ($LASTEXITCODE -eq 2) ''
} finally {
    Pop-Location
}
if ($script:failed -gt 0) { exit 1 }
exit 0
