#!/bin/bash
#SBATCH --job-name=s3-soa

set -Eeuo pipefail
export LD_LIBRARY_PATH="/opt/gcc-14/lib64${LD_LIBRARY_PATH:+:$LD_LIBRARY_PATH}"

echo "--- RUNNING SCENARIO 3 (SOA) | TIME ---"
perf stat -r 5 $SLURM_SUBMIT_DIR/out/build/default/soa/Release/render-soa \
    $SLURM_SUBMIT_DIR/ftest/configs/config3.txt \
    $SLURM_SUBMIT_DIR/ftest/scenes/scene3.txt \
    $SLURM_SUBMIT_DIR/s3_soa.ppm