#!/bin/bash
set -Eeuo pipefail
export LD_LIBRARY_PATH="/opt/gcc-14/lib64${LD_LIBRARY_PATH:+:$LD_LIBRARY_PATH}"

# Carpeta de salida
mkdir -p benchmarks/results

# Recorremos todos los archivos de escena
for scene in benchmarks/benchmark_*_scene.txt; do
    # Extraer nombre base (low, medium, high)
    base_name=$(basename "$scene" _scene.txt)
    config="benchmarks/benchmark_${base_name}_config.txt"

    echo "--- Running AOS on $base_name ---"
    # Ejecutar benchmarks con perf
    perf stat -r 5 -e cycles,instructions,task-clock,context-switches \
        -o benchmarks/results/aos_${base_name}.log \
        ./render-aos "$config" "$scene" "benchmarks/results/aos_${base_name}.ppm"

    echo "--- Running SOA on $base_name ==="
    perf stat -r 5 -e cycles,instructions,task-clock,context-switches \
        -o benchmarks/results/soa_${base_name}.log \
        ./render-soa "$config" "$scene" "benchmarks/results/soa_${base_name}.ppm"

done

echo "--- Realizados todos los benchmarks. Logs guardados en benchmarks/results/ ---"
