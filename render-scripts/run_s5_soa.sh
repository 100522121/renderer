#!/bin/bash
#SBATCH --job-name=s5-soa

set -Eeuo pipefail
export LD_LIBRARY_PATH="/opt/gcc-14/lib64${LD_LIBRARY_PATH:+:$LD_LIBRARY_PATH}"

echo "--- RUNNING SCENARIO 5 (SOA) | TIME ---"
perf stat -r 5 $SLURM_SUBMIT_DIR/out/build/default/soa/Release/render-soa \
    $SLURM_SUBMIT_DIR/ftest/configs/config5.txt \
    $SLURM_SUBMIT_DIR/ftest/scenes/scene5.txt \
    $SLURM_SUBMIT_DIR/s5_soa.ppm
