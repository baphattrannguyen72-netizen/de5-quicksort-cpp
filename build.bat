@echo off
setlocal
echo ============================================================
echo   BIEN DICH DU AN C++17 - DE 5: QUICKSORT
echo ============================================================

if not exist build mkdir build

where cl >nul 2>nul
if %ERRORLEVEL%==0 goto USE_MSVC

if exist "C:\Program Files\Microsoft Visual Studio\18\Insiders\VC\Auxiliary\Build\vcvars64.bat" (
    call "C:\Program Files\Microsoft Visual Studio\18\Insiders\VC\Auxiliary\Build\vcvars64.bat" >nul
    goto USE_MSVC
)

if exist "C:\Program Files\Microsoft Visual Studio\2022\Community\VC\Auxiliary\Build\vcvars64.bat" (
    call "C:\Program Files\Microsoft Visual Studio\2022\Community\VC\Auxiliary\Build\vcvars64.bat" >nul
    goto USE_MSVC
)

where g++ >nul 2>nul
if %ERRORLEVEL%==0 goto USE_GCC

echo [ERROR] Khong tim thay MSVC (cl.exe) hoac MinGW (g++).
exit /b 1

:USE_MSVC
echo [BUILD] Dung MSVC C++17 (/O2 /EHsc /utf-8)...
cl /nologo /std:c++17 /O2 /W4 /EHsc /utf-8 /Isrc src\main.cpp /Fe:build\de5_quicksort.exe /Fo:build\main.obj
if %ERRORLEVEL% neq 0 exit /b %ERRORLEVEL%
echo [OK] Da tao file: build\de5_quicksort.exe
exit /b 0

:USE_GCC
echo [BUILD] Dung g++ C++17 (-O2)...
g++ -std=c++17 -O2 -Wall -Wextra -Isrc src/main.cpp -o build/de5_quicksort.exe
if %ERRORLEVEL% neq 0 exit /b %ERRORLEVEL%
echo [OK] Da tao file: build\de5_quicksort.exe
exit /b 0
