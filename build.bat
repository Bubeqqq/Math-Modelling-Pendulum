@echo off
rem Configure and build the project (release). Usage: build.bat
setlocal
cd /d "%~dp0"

where cmake >nul 2>&1
if errorlevel 1 (
    echo Error: cmake not found. Install: winget install Kitware.CMake Ninja-build.Ninja
    echo Then reopen the terminal.
    goto :terminate
)

cmake --preset release || goto :terminate
cmake --build --preset release || goto :terminate
exit /b 0

:terminate
pause
exit /b 1