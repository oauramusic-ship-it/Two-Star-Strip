@echo off
setlocal
echo ============================================================
echo   Building Two Star Strip VST3 for Windows (FL Studio x64)
echo ============================================================
echo.

where cmake >nul 2>nul
if %errorlevel% neq 0 (
    echo [ERROR] CMake was not found in PATH.
    echo Install CMake from https://cmake.org/download/ and Visual Studio Build Tools 2022.
    pause
    exit /b 1
)

cmake -B build -G "Visual Studio 17 2022" -A x64
if %errorlevel% neq 0 (
    echo [ERROR] CMake configure failed. Ensure Visual Studio 2022 C++ Desktop workload is installed.
    pause
    exit /b 1
)

cmake --build build --config Release --target TwoStarStrip_VST3
if %errorlevel% neq 0 (
    echo [ERROR] VST3 compilation failed.
    pause
    exit /b 1
)

set "VST3_SRC=build\TwoStarStrip_artefacts\Release\VST3\Two Star Strip.vst3"
set "VST3_DEST=%CommonProgramFiles%\VST3\Two Star Strip.vst3"

echo.
echo Copying VST3 bundle to "%VST3_DEST%"...
if exist "%VST3_DEST%" rmdir /s /q "%VST3_DEST%"
xcopy /E /I /Y "%VST3_SRC%" "%VST3_DEST%"

echo.
echo [DONE] Installed to %VST3_DEST%
echo Open FL Studio -> Options -> Manage Plugins -> Find installed plugins!
pause
