# Builds the hkl compiler from src\.
#
#   .\bootstrap.ps1            build\hklc.exe from src\
#
# The compiler is written in hkl, so it takes a compiler to build it: that of the
# release named in the file `stage0` (stage 0). It builds the compiler from src\
# (stage 1), which then builds itself (build\hklc.exe). So src\ uses only what the
# language and the std of that release have; something new is used there once a
# release has it, and `stage0` has moved on to that release.
#
# Stage 0 comes from one of two places:
# - the submodule bootstrap\ (hkl-llvm-bootstrap), when it is checked out: the
#   compiler of the release as LLVM IR, which clang builds. Nothing is downloaded.
#   `git submodule update --init --checkout bootstrap` fetches it.
# - else the archive of the release for this system, downloaded once into
#   build\stage0\ and checked against the SHA-256 in `stage0`.

$ErrorActionPreference = 'Stop'
$ProgressPreference = 'SilentlyContinue'
$root = $PSScriptRoot
$build = Join-Path $root 'build'
New-Item -ItemType Directory -Force $build | Out-Null
$repo = if ($env:HKL_REPO) { $env:HKL_REPO } else { 'Hyper-Kepler-Language/hkl' }

function Invoke-Step([string]$What, [scriptblock]$Run) {
    Write-Host "== $What" -ForegroundColor Cyan
    & $Run
    if ($LASTEXITCODE -ne 0) {
        throw "$What failed (exit code $LASTEXITCODE)"
    }
}

$arch = if ($env:PROCESSOR_ARCHITECTURE -eq 'ARM64') { 'arm64' } else { 'x64' }
$system = "windows-$arch"

$pinned = Join-Path $root 'stage0'
if (-not (Test-Path $pinned)) {
    throw 'the file stage0 names the release that builds the compiler, and there is none'
}
$lines = Get-Content $pinned
$tag = $lines[0].Trim()
$place = Join-Path $build "stage0\$tag"
New-Item -ItemType Directory -Force $place | Out-Null
$stage0 = Join-Path $place 'hklc.exe'

$version = Join-Path $root 'bootstrap\VERSION'
# A bootstrap\ that is checked out at another release is moved to this one, if it can.
if ((Test-Path (Join-Path $root 'bootstrap\.git')) -and (Test-Path $version) -and ((Get-Content $version -Raw).Trim() -ne $tag)) {
    $bootstrapDir = Join-Path $root 'bootstrap'
    # A tag that hkl-llvm-bootstrap does not have yet is no failure: the release is
    # downloaded instead. What git says about it on its error output must not stop
    # the script.
    $stopping = $ErrorActionPreference
    $ErrorActionPreference = 'Continue'
    git -C $bootstrapDir fetch -q origin "refs/tags/${tag}:refs/tags/$tag" 2>&1 | Out-Null
    if ($LASTEXITCODE -eq 0) { git -C $bootstrapDir checkout -q $tag 2>&1 | Out-Null }
    $ErrorActionPreference = $stopping
    $global:LASTEXITCODE = 0
}
if (Test-Path $stage0) {
    Write-Host "== stage 0: hklc $tag, built before" -ForegroundColor Cyan
} elseif ((Test-Path $version) -and ((Get-Content $version -Raw).Trim() -eq $tag)) {
    # LLVM 15 and later want pointers written as `ptr`; before that as `i8*`.
    $clang = if ($env:HKL_CC) { $env:HKL_CC } else { 'clang' }
    $first = (& cmd /c "$clang --version") | Select-Object -First 1
    $major = if ($first -match 'version (\d+)') { [int]$Matches[1] } else { 15 }
    $ir = if ($major -ge 15) { 'hklc-windows.ll' } else { 'hklc-windows-typed.ll' }
    # The compiler goes deep into its own calls: like every hkl program, it gets 8 MB
    # of stack, which Windows only gives when it is asked for.
    Invoke-Step "stage 0: clang builds hklc $tag from bootstrap\$ir" { cmd /c "$clang -w -O1 `"$(Join-Path $root "bootstrap\$ir")`" -Wl,/STACK:8388608 -o `"$stage0`"" }
} else {
    if (Test-Path $version) {
        Write-Host "bootstrap\ holds $((Get-Content $version -Raw).Trim()), not ${tag}: the release is downloaded instead"
    }
    $archive = "hkl-$system.zip"
    Write-Host "== stage 0: hklc $tag for $system, downloaded" -ForegroundColor Cyan
    $zip = Join-Path $place $archive
    Invoke-WebRequest "https://github.com/$repo/releases/download/$tag/$archive" -OutFile $zip
    $line = $lines | Select-Object -Skip 1 | Where-Object { $_.Trim().EndsWith(" $archive") } | Select-Object -First 1
    $sum = if ($line) { ($line.Trim() -split '\s+')[0] } else { '' }
    $got = (Get-FileHash $zip -Algorithm SHA256).Hash.ToLower()
    if (-not $sum -or $sum.ToLower() -ne $got) {
        Remove-Item $zip
        throw "$archive of $tag does not have the SHA-256 that stage0 says: it is not used"
    }
    Expand-Archive $zip $place -Force
    Move-Item (Join-Path $place "hkl-$system\hklc.exe") $stage0
    Remove-Item -Recurse -Force (Join-Path $place "hkl-$system"), $zip
}

$main = Join-Path $root 'src\main.hkl'
$stage1 = Join-Path $build 'hklc1.exe'
$final = Join-Path $build 'hklc.exe'
Invoke-Step "stage 1: hklc $tag builds the compiler from src\" { & $stage0 build $main -o $stage1 }
Invoke-Step 'stage 2: the compiler builds itself' { & $stage1 build $main -o $final }
Remove-Item $stage1 -Force
Write-Host "Built $final" -ForegroundColor Green
