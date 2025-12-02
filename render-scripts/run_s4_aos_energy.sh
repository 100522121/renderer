#!/bin/bash
#SBATCH --job-name=s4-aos-full

set -Eeuo pipefail
export LD_LIBRARY_PATH="/opt/gcc-14/lib64${LD_LIBRARY_PATH:+:$LD_LIBRARY_PATH}"

perf stat -r 1 -e task-clock,power/energy-pkg/,power/energy-cores/,power/energy-ram/ \
    $SLURM_SUBMIT_DIR/out/build/default/aos/Release/render-aos \
    $SLURM_SUBMIT_DIR/ftest/configs/config4.txt \
    $SLURM_SUBMIT_DIR/ftest/scenes/scene4.txt \
    $SLURM_SUBMIT_DIR/s4_aos.ppm