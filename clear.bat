@echo off
cd /d "%~dp0"

if not exist build (
    echo Rien a supprimer.
    pause
    exit /b 0
)

rmdir /s /q build
if exist build (
    echo [ERREUR] Impossible de tout supprimer. Ferme Visual Studio et relance.
    pause
    exit /b 1
)

echo Dossier build supprime.
pause
