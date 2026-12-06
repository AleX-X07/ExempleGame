@echo off
setlocal
cd /d "%~dp0"

where cmake >nul 2>&1
if errorlevel 1 (
    echo [ERREUR] CMake est introuvable dans le PATH.
    echo Installe CMake ou ajoute-le au PATH, puis relance ce script.
    pause
    exit /b 1
)

echo === Generation avec Visual Studio 2026 (.slnx) ===
cmake -S . -B build -G "Visual Studio 18 2026" -A x64
if errorlevel 1 (
    echo.
    echo [INFO] Visual Studio 2026 non disponible, essai avec Visual Studio 2022 (.sln)...
    cmake -S . -B build -G "Visual Studio 17 2022" -A x64
    if errorlevel 1 (
        echo [ERREUR] La generation a echoue.
        pause
        exit /b 1
    )
)

echo.
if exist "build\ExempleGame.slnx" (
    echo Solution generee : build\ExempleGame.slnx
    start "" "build\ExempleGame.slnx"
) else if exist "build\ExempleGame.sln" (
    echo Solution generee : build\ExempleGame.sln
    start "" "build\ExempleGame.sln"
) else (
    echo [ERREUR] Aucune solution trouvee dans build\
    pause
    exit /b 1
)

endlocal