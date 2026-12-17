# Text on a console: what a program writes to a console whose code page is not UTF-8,
# and what is typed into one. test.ps1 runs it after the paths that are not ASCII; it
# can run alone too:
#
#   .\tests\console.ps1 [-Hklc build\hklc.exe]
#
# The program (tests\console) runs in a console of its own, which has no window. It
# reads back what that console shows and writes what it found into a file. There is no
# console.sh: the other systems have no code page of a console.

param(
    [string]$Hklc = ''
)

$ErrorActionPreference = 'Stop'
$root = Split-Path $PSScriptRoot
if (-not $Hklc) { $Hklc = Join-Path $root 'build\hklc.exe' }
$Hklc = (Resolve-Path $Hklc).Path
$out = Join-Path $root 'build\console-tests'
$program = Join-Path $out 'console.exe'
$report = Join-Path $out 'report.txt'
if (Test-Path $out) { Remove-Item -Recurse -Force $out }
New-Item -ItemType Directory -Force $out | Out-Null

Push-Location $root
try {
    & $Hklc build tests\console\main.hkl -o $program
    if ($LASTEXITCODE -ne 0) {
        Write-Host 'FAILED console: the program does not build'
        exit 1
    }
} finally {
    Pop-Location
}

# CreateNoWindow without a stream taken away: Windows gives the program a new console
# that is never shown.
$start = New-Object System.Diagnostics.ProcessStartInfo
$start.FileName = $program
$start.Arguments = "`"$report`" `"$Hklc`""
$start.WorkingDirectory = $root
$start.UseShellExecute = $false
$start.CreateNoWindow = $true
$process = [System.Diagnostics.Process]::Start($start)
$failed = 0
if (-not $process.WaitForExit(60000)) {
    # With the programs it started, which would keep its file.
    & taskkill.exe /T /F /PID $process.Id *> $null
    $process.WaitForExit()
    Write-Host 'FAILED console: the program did not end within a minute'
    $failed = 1
} elseif ($process.ExitCode -ne 0) {
    Write-Host "FAILED console: the program ended with $($process.ExitCode)"
    $failed = 1
}
$lines = @()
if (Test-Path $report) { $lines = @([System.IO.File]::ReadAllLines($report)) }
if ($lines.Count -eq 0) {
    Write-Host 'FAILED console: the program reported nothing'
    $failed = 1
}
foreach ($line in $lines) {
    Write-Host $line
    if (-not $line.StartsWith('ok ')) { $failed = 1 }
}
exit $failed
