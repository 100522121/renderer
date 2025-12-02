#!/bin/bash
#SBATCH --job-name=s4-aos

set -Eeuo pipefail
export LD_LIBRARY_PATH="/opt/gcc-14/lib64${LD_LIBRARY_PATH:+:$LD_LIBRARY_PATH}"

echo "--- RUNNING SCENARIO 4 (AOS) | TIME ---"
perf stat -r 5 $SLURM_SUBMIT_DIR/out/build/default/aos/Release/render-aos \
    $SLURM_SUBMIT_DIR/ftest/configs/config4.txt \
    $SLURM_SUBMIT_DIR/ftest/scenes/scene4.txt \
    $SLURM_SUBMIT_DIR/s4_aos.ppm