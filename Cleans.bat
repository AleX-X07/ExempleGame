@echo off
setlocal
cd /d "%~dp0"

echo === Nettoyage du projet ===
echo.

call :remove_dir "build"
call :remove_dir "out"
call :remove_dir "x64"
call :remove_dir ".vs"
call :remove_dir ".cache"
call :remove_dir "CMakeFiles"

rem Dossiers de CLion (cmake-build-debug, cmake-build-release...)
for /d %%D in ("cmake-build-*") do call :remove_dir "%%D"

rem Dossiers x64 / .vs laisses par l'ancien .vcxproj dans les sous-projets
call :remove_dir "EZ-Engine\x64"
call :remove_dir "EZ-Engine\.vs"
call :remove_dir "Game\x64"
call :remove_dir "Game\.vs"

rem Fichiers de cache CMake a la racine
if exist "CMakeCache.txt" del /q "CMakeCache.txt"
if exist "CMakeUserPresets.json" echo [INFO] CMakeUserPresets.json conserve.

echo.
echo === Nettoyage termine ===
pause
endlocal
exit /b 0

:remove_dir
if exist %1 (
    echo Suppression de %~1
    rmdir /s /q %1
)
exit /b 0