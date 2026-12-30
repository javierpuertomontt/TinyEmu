@echo off
rem Tries out all parts of Tinydroid on this computer; the result is in storage\check.txt
rem It takes the newest TinyEmu-v....exe in this folder
set "P=%~dp0TinyEmu.exe"
for /f "delims=" %%f in ('dir /b /o:d "%~dp0TinyEmu-v*.exe" 2^>nul') do set "P=%~dp0%%f"
start "" "%P%" --check %*
