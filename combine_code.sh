#!/bin/bash

# --- Configuración ---
OUTPUT_FILE="project_snapshot.txt"

# Archivos específicos de la raíz que queremos incluir
ROOT_FILES=(
    "CMakeLists.txt"
    "CMakePresets.json"
    ".clang-format"
    ".clang-tidy"
    ".gitignore"
    "README.md"
)

# Directorios para buscar archivos de código y CMakeLists.txt de subdirectorios
SEARCH_DIRS="./common ./aos ./soa ./utcommon ./utaos ./utsoa"

# --- Ejecución ---
# Limpia el archivo de salida si ya existe
> "$OUTPUT_FILE"

echo "Creando una instantánea del proyecto en $OUTPUT_FILE..."
echo "----------------------------------------------------"

# --- Parte 1: Añadir archivos de la raíz ---
echo "Añadiendo archivos de configuración de la raíz..."
for file in "${ROOT_FILES[@]}"; do
    if [ -f "$file" ]; then
        echo "--- START OF FILE $file ---" >> "$OUTPUT_FILE"
        cat "$file" >> "$OUTPUT_FILE"
        echo -e "\n\n" >> "$OUTPUT_FILE"
    fi
done

# --- Parte 2: Añadir archivos de código y CMakeLists de subdirectorios ---
echo "Añadiendo código fuente y CMakeLists de subdirectorios..."
find $SEARCH_DIRS \( -name "*.hpp" -o -name "*.cpp" -o -name "CMakeLists.txt" \) -print0 | while IFS= read -r -d $'\0' filename; do
    
    echo "Añadiendo $filename..."
    
    # Añade el encabezado con el nombre del archivo
    echo "--- START OF FILE $filename ---" >> "$OUTPUT_FILE"
    
    # Añade el contenido del archivo
    cat "$filename" >> "$OUTPUT_FILE"
    
    # Añade un par de líneas en blanco para separar visualmente
    echo -e "\n\n" >> "$OUTPUT_FILE"

done

echo "----------------------------------------------------"
echo "¡Proceso completado! Puedes copiar el contenido de $OUTPUT_FILE."