@echo off
rem Commit all changes and push them to GitHub.
rem Usage: update.bat ["commit message"]
setlocal
cd /d "%~dp0"

set "message=%~1"
if not defined message set "message=updated"

echo.
echo  UPDATING...
echo.

echo  * Staging changes
git add -A || goto :fail
git status --short

git diff --cached --quiet
if errorlevel 1 (
	echo.
	echo  * Committing
	git commit --quiet -m "%message%" || goto :fail
	git log -1 --format="    %%h %%s"
) else (
	echo     nothing new to commit
)

echo.
echo  * Syncing with GitHub
git pull --rebase --quiet || goto :fail

echo.
echo  * Pushing
set ahead=0
for /f %%i in ('git rev-list --count @{u}..HEAD') do set ahead=%%i
if "%ahead%"=="0" (
	echo     nothing to push
) else (
	git push --quiet || goto :fail
	echo     %ahead% commit^(s^) pushed
)

echo.
echo  All done!
echo.
pause
exit /b 0

:fail
echo.
echo  Something went wrong. Stopped at the step above.
echo.
pause
exit /b 1
