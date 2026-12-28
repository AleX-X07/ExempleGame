@echo off
setlocal
cd /d "%~dp0"

where git >nul 2>nul
if errorlevel 1 (
    echo [ERREUR] Git est introuvable. Installe-le puis relance.
    goto :fail
)
where cmake >nul 2>nul
if errorlevel 1 (
    echo [ERREUR] CMake est introuvable. Installe-le puis relance.
    goto :fail
)

rem Utilise VCPKG_ROOT si c'est un clone git, sinon le dossier vcpkg de l'utilisateur
if not exist "%VCPKG_ROOT%\.git" set "VCPKG_ROOT=%USERPROFILE%\vcpkg"

if not exist "%VCPKG_ROOT%\.git" (
    echo Installation de vcpkg dans "%VCPKG_ROOT%"...
    git clone https://github.com/microsoft/vcpkg.git "%VCPKG_ROOT%"
    if errorlevel 1 goto :fail
) else (
    echo Mise a jour de vcpkg...
    git -C "%VCPKG_ROOT%" pull --ff-only
    if errorlevel 1 goto :fail
)

call "%VCPKG_ROOT%\bootstrap-vcpkg.bat" -disableMetrics
if errorlevel 1 goto :fail

git submodule update --init --recursive
if errorlevel 1 goto :fail

cmake --preset default
if errorlevel 1 goto :fail

echo.
echo Solution generee dans le dossier build.
pause
exit /b 0

:fail
echo.
echo [ERREUR] La generation a echoue.
pause
exit /b 1
