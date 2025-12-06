#!/bin/bash

# Nombre del archivo de salida
OUTPUT_FILE="codigo_unido.txt"

# Extensiones de archivo que deseas incluir (ej: .js, .py, .java, .c, .html, .css, .sh)
# Sepáralas con un espacio dentro de las comillas.
FILE_EXTENSIONS=".js .py .java .c .cpp .h .sh .html .css .txt .json .md"

# --- Inicio del Script ---

echo "🚀 Iniciando la unión de archivos de código..."
echo "Los resultados se guardarán en: $OUTPUT_FILE"

# 1. Limpiar el archivo de salida si ya existe
> $OUTPUT_FILE

# 2. Iterar sobre cada extensión de archivo
for ext in $FILE_EXTENSIONS; do
    echo "🔍 Buscando archivos con extensión: *$ext"

    # Buscar archivos y unirlos, agregando una cabecera para identificar el archivo original
    find . -type f -name "*$ext" -not -path "./$OUTPUT_FILE" | while read -r file; do
        # Omitir el propio script si tiene una extensión de código (ej: .sh)
        if [[ "$file" == "./$(basename "$0")" ]]; then
            continue
        fi

        # Agregar una cabecera de separación y el contenido del archivo
        echo "==================================================" >> $OUTPUT_FILE
        echo "ARCHIVO: $file" >> $OUTPUT_FILE
        echo "==================================================" >> $OUTPUT_FILE
        cat "$file" >> $OUTPUT_FILE
        echo "" >> $OUTPUT_FILE # Añadir una línea en blanco para mayor separación
    done
done

echo "✅ Proceso completado. Todo el código se ha unido en $OUTPUT_FILE."