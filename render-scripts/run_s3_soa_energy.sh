#!/bin/bash
#SBATCH --job-name=s3-soa-full

set -Eeuo pipefail
export LD_LIBRARY_PATH="/opt/gcc-14/lib64${LD_LIBRARY_PATH:+:$LD_LIBRARY_PATH}"

perf stat -r 3 -e task-clock,power/energy-pkg/,power/energy-cores/,power/energy-ram/ \
    $SLURM_SUBMIT_DIR/out/build/default/soa/Release/render-soa \
    $SLURM_SUBMIT_DIR/ftest/configs/config3.txt \
    $SLURM_SUBMIT_DIR/ftest/scenes/scene3.txt \
    $SLURM_SUBMIT_DIR/s3_soa.ppm