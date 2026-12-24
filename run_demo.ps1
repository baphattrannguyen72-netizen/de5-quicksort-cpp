# Script chay demo tai lap tron bo bang C++17 (De 5 - QuickSort)
# Cach dung: mo PowerShell tai thu muc repo va chay: .\run_demo.ps1

$ErrorActionPreference = "Stop"
[Console]::OutputEncoding = [System.Text.Encoding]::UTF8

Write-Host "============================================================" -ForegroundColor Cyan
Write-Host "  DEMO TAI LAP THUC NGHIEM C++17 - DE 5: DE QUY & QUICKSORT" -ForegroundColor Cyan
Write-Host "============================================================" -ForegroundColor Cyan
Write-Host ""

Write-Host "[Buoc 1/3] Bien dich C++17 (Release /O2)..." -ForegroundColor Yellow
cmd /c build.bat
if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }
Write-Host ""

Write-Host "[Buoc 2/3] Chay toan bo: Env + Unit Tests + Benchmark + Charts + LeetCode..." -ForegroundColor Yellow
.\build\de5_quicksort.exe all
if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }
Write-Host ""

Write-Host "[Buoc 3/3] Hoan tat! Cac file ket qua:" -ForegroundColor Green
Get-ChildItem -Path "results" -Recurse | Select-Object FullName, Length | Format-Table -AutoSize
