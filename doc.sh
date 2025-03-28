#!/bin/bash

DEST="docs_tmp"

echo "📂 Verificando documentación..."

# Si no se ha descomprimido aún
if [ ! -f "$DEST/html/index.html" ]; then
    echo "🔄 Descomprimiendo docs.zip..."
    unzip -q docs.zip -d "$DEST"
fi

# Abrir index.html
if [ -f "$DEST/html/index.html" ]; then
    echo "🌐 Abriendo documentación..."
    xdg-open "$DEST/html/index.html" >/dev/null 2>&1 || open "$DEST/html/index.html"
else
    echo "❌ No se encontró html/index.html dentro de docs.zip"
fi
