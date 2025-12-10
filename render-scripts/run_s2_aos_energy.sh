#!/bin/bash
#SBATCH --job-name=s2-aos-full

set -Eeuo pipefail
export LD_LIBRARY_PATH="/opt/gcc-14/lib64${LD_LIBRARY_PATH:+:$LD_LIBRARY_PATH}"

perf stat -r 5 -e power/energy-pkg/,power/energy-ram/ \
    $SLURM_SUBMIT_DIR/out/build/default/aos/Release/render-aos \
    $SLURM_SUBMIT_DIR/ftest/configs/config2.txt \
    $SLURM_SUBMIT_DIR/ftest/scenes/scene2.txt \
    $SLURM_SUBMIT_DIR/s2_aos.ppm