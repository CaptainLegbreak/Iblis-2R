@echo off
rem Iblis 2R - contributor setup (Windows). Needs Python 3.9+ and Git for Windows in PATH.
rem Install the compiler first: Visual Studio Installer, Modify, Individual components,
rem "MSVC v142 - VS 2019 C++ x64/x86 build tools (v14.28-16.9)".
cd /d "%~dp0"
where py >nul 2>nul && (py -3 tools\setup.py %*) || (python tools\setup.py %*)
if errorlevel 1 (echo. & echo Setup stopped: read the error above, fix it, and run Get-Started.cmd again.) else (py -3 tools\board.py --open 10 2>nul || python tools\board.py --open 10)
echo.
pause
