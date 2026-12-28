# MinGW (Dev-Cpp g++) one-click build and run gtest tests
# Usage: open PowerShell in project root, run  powershell -ExecutionPolicy Bypass -File .\build.ps1

$ErrorActionPreference = "Stop"

# 1. Locate g++: use Dev-Cpp MinGW if not in PATH
if (-not (Get-Command g++ -ErrorAction SilentlyContinue)) {
    $mingwBin = "C:\Program Files (x86)\Dev-Cpp\MinGW64\bin"
    if (Test-Path $mingwBin) {
        $env:PATH = "$mingwBin;$env:PATH"
    } else {
        Write-Error "g++ not found. Please install MinGW first."
    }
}

$root       = $PSScriptRoot
$gtestSrc   = Join-Path $root "thirdparty\gtest-src\googletest"
$build      = Join-Path $root "build"
$libDir     = Join-Path $build "lib"
$objDir     = Join-Path $build "obj"
New-Item -ItemType Directory -Force -Path $libDir, $objDir | Out-Null

$flags = @("-std=c++11", "-O2", "-Wall", "-static", "-static-libgcc", "-static-libstdc++")
$inc   = @("-I", (Join-Path $gtestSrc "include"), "-I", $gtestSrc)

Write-Host "===== 1. Build gtest static library =====" -ForegroundColor Cyan
& g++ @flags -c (Join-Path $gtestSrc "src\gtest-all.cc") @inc -o (Join-Path $objDir "gtest-all.o")
if ($LASTEXITCODE -ne 0) { Write-Error "Failed to compile gtest-all.cc" }

& ar rcs (Join-Path $libDir "libgtest.a") (Join-Path $objDir "gtest-all.o")
if ($LASTEXITCODE -ne 0) { Write-Error "Failed to archive libgtest.a" }

Write-Host "===== 2. Compile sources and tests, link =====" -ForegroundColor Cyan
$sources = @(
    (Join-Path $root "src\Calculator.cpp"),
    (Join-Path $root "src\StringUtil.cpp"),
    (Join-Path $root "test\main.cpp"),
    (Join-Path $root "test\CalculatorTest.cpp"),
    (Join-Path $root "test\StringUtilTest.cpp")
)
$outExe = Join-Path $build "gtest-demo.exe"
& g++ @flags $sources "-I" (Join-Path $root "src") @inc "-L" $libDir "-lgtest" "-o" $outExe
if ($LASTEXITCODE -ne 0) { Write-Error "Failed to link test executable" }

Write-Host "===== 3. Run tests =====" -ForegroundColor Cyan
& $outExe
if ($LASTEXITCODE -ne 0) { Write-Error "Some tests failed" }

Write-Host "`nDone. Output: $outExe" -ForegroundColor Green
