#!/bin/bash

DEST="docs_tmp"

echo "📂 Verificando documentación..."

# Verificar que 'unzip' esté instalado
if ! command -v unzip >/dev/null 2>&1; then
    echo "❌ El comando 'unzip' no está instalado. Instálalo con 'sudo apt install unzip'."
    exit 1
fi

# Si no se ha descomprimido aún
if [ ! -d "$DEST" ]; then
    if [ -f "docs.zip" ]; then
        echo "🔄 Descomprimiendo docs.zip..."
        unzip -q docs.zip -d "$DEST"
    else
        echo "❌ Archivo docs.zip no encontrado."
        exit 1
    fi
fi

# Buscar el archivo index.html dentro de la carpeta descomprimida
INDEX_PATH=$(find "$DEST" -type f -name "index.html" | head -n 1)

if [ -n "$INDEX_PATH" ]; then
    HTML_DIR=$(dirname "$INDEX_PATH")
    echo "🌐 Abriendo documentación desde $(realpath "$HTML_DIR") ..."
    cd "$HTML_DIR" || exit 1

    # Abrir el index.html desde su directorio
    if command -v xdg-open >/dev/null 2>&1; then
        xdg-open "index.html" >/dev/null 2>&1
    elif command -v open >/dev/null 2>&1; then
        open "index.html"
    else
        echo "❌ No se pudo abrir el navegador. Instala 'xdg-open' o usa 'open'."
    fi
else
    echo "❌ No se encontró ningún index.html dentro del ZIP."
    exit 1
fi
