@echo off
setlocal

echo 📂 Verificando documentación...

REM Carpeta donde se descomprime
set DEST=docs_tmp

REM Solo descomprime si no existe ya
IF NOT EXIST "%DEST%\html\index.html" (
    echo 🔄 Descomprimiendo docs.zip...
    powershell -Command "Expand-Archive -Path 'docs.zip' -DestinationPath '%DEST%'"
)

REM Abrir index.html si existe
IF EXIST "%DEST%\html\index.html" (
    echo 🌐 Abriendo documentación...
    start "" "%DEST%\html\index.html"
) ELSE (
    echo ❌ No se encontró index.html dentro de docs.zip.
)

pause
