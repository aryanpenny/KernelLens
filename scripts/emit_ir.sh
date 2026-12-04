#!/usr/bin/env bash
# Makes, for every kernel at every optimization level:
#   results/ir/<kernel>_<level>.ll       LLVM IR (compiler's halfway translation)
#   results/asm/<kernel>_<level>.s       assembly (CPU instructions)
#   results/remarks/<kernel>_<level>.txt compiler reports: what it optimized, and why not
#
# Run from the project folder:   ./scripts/emit_ir.sh

set -e   # stop at the first error, so a broken step is never silently skipped

mkdir -p results/ir results/asm results/remarks

# emit <kernel> <name used in file names> <compiler flags>
emit() {
    kernel=$1
    name=$2
    flags=$3
    src="src/kernels/$kernel.cpp"
    out="${kernel}_${name}"

    # $flags has no quotes on purpose: "-O2 -ffast-math" must become two separate flags.
    clang++ $flags -S -emit-llvm "$src" -o "results/ir/$out.ll"
    clang++ $flags -S "$src" -o "results/asm/$out.s"

    # Remarks are printed on the error channel (2>), so we save that channel to a file.
    #   -Rpass          what WAS done   (vectorizing, unrolling, LICM = moving work out of loops)
    #   -Rpass-missed   what was NOT done
    #   -Rpass-analysis WHY it was not done
    clang++ $flags -c "$src" -o /dev/null \
        -Rpass='loop-vectorize|loop-unroll|licm' \
        -Rpass-missed='loop-vectorize' \
        -Rpass-analysis='loop-vectorize' \
        2> "results/remarks/$out.txt"

    echo "done: $out   ($flags)"
}

for kernel in vectadd reduce matmul; do
    emit $kernel O0          "-O0"
    emit $kernel O1          "-O1"
    emit $kernel O2          "-O2"
    emit $kernel O3          "-O3"
    emit $kernel O2_fastmath "-O2 -ffast-math"   # for the float-reduction finding
done
