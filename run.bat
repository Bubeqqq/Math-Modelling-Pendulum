@echo off
rem Run the built program (release), then wait for a key. Usage: run.bat
setlocal
cd /d "%~dp0"

if not exist "build\release\pendulum.exe" (
    echo Error: build\release\pendulum.exe not found. Run build.bat first.
    pause
    exit /b 1
)

"build\release\pendulum.exe"
set "code=%errorlevel%"
pause
exit /b %code%
