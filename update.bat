@echo off
rem Windows: double-click to run update.sh in a Git Bash window.
cd /d "%~dp0"
set "MINTTY=%ProgramFiles%\Git\usr\bin\mintty.exe"
if not exist "%MINTTY%" set "MINTTY=%LocalAppData%\Programs\Git\usr\bin\mintty.exe"
if not exist "%MINTTY%" (
	echo Git for Windows not found.
	pause
	exit /b 1
)
set CHERE_INVOKING=1
start "" "%MINTTY%" -s 100,45 -t Update /usr/bin/bash -l ./update.sh
