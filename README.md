# KernelLens

How does compiler optimization change code, and how much faster does it get?

KernelLens compiles three small C++ kernels with Clang/LLVM at different
optimization levels (`-O0` to `-O3`, plus `-ffast-math`). For each build it:

1. saves the LLVM IR, the assembly and the compiler's optimization reports, and
2. checks the results against a reference, then times each kernel.

Scope: CPU code generation only.

## Kernels

| Kernel | What it does | Size used in the benchmark |
|---|---|---|
| `vectadd` | `c[i] = a[i] + b[i]` | 1,000,000 floats |
| `reduce` | sum of all elements | 1,000,000 floats |
| `matmul` | `C = A × B` for square matrices (row-major) | 256 × 256 |

## Project layout

```
src/kernels/   the three kernels (the only code whose flags change)
src/verify/    reference implementations and a PASS/FAIL check
src/bench/     benchmark harness: warmup, correctness check, 20 timed runs, CSV
scripts/       emit_ir.sh: IR, assembly and optimization remarks for every level
results/       generated output (ir/, asm/, remarks/)
```

## Build and run

Requires Clang 18 and CMake 3.20 or newer.

```bash
# Set up the build. KERNEL_FLAGS applies to the kernels only;
# everything else is always built at -O2.
cmake -B build -DCMAKE_CXX_COMPILER=clang++ -DKERNEL_FLAGS="-O2"
cmake --build build

./build/check          # correctness: PASS/FAIL per kernel
./build/bench          # timing: one CSV line per kernel
./build/bench_broken   # harness self-test: must print "FAIL, not timing"

./scripts/emit_ir.sh   # IR, assembly and remarks for O0, O1, O2, O3, O2 + fast-math
```

To benchmark another level, rerun the first two commands with a different
`KERNEL_FLAGS`, for example `"-O0"` or `"-O2 -ffast-math"`.

## Methodology

- Only the kernel files change flags. The harness is always `-O2`, so a speed
  difference comes from the kernel alone.
- Fixed random seed (42), so every build gets the same inputs.
- 3 warmup runs, then 20 timed runs with `std::chrono::steady_clock`.
- Results are checked against a `double`-precision reference with a relative
  tolerance **before** any timing is recorded. A deliberately broken kernel
  (`bench_broken`) confirms that a wrong result is never timed.
- A compiler barrier (`do_not_optimize`) stops the compiler from deleting the
  timed work.
- The median is the main reported number.

**Test machine:** Intel Core i5-11400H, Ubuntu Linux, Clang 18.1.3, CMake 3.28.3.
Built without `-march=native` (generic x86-64 target).

## Results

Median time per run, in milliseconds (from `./build/bench`):

| Kernel flags | vectadd | reduce | matmul |
|---|---|---|---|
| `-O0` | 1.58 | 2.23 | 37.85 |
| `-O1` | 0.56 | 0.96 | 14.24 |
| `-O2` | 0.40 | 0.96 | 13.37 |
| `-O3` | 0.36 | 0.93 | 13.07 |
| `-O2 -ffast-math` | 0.52| 0.12|11.4 |

## Finding: the float sum does not vectorize without `-ffast-math`

**Expectation.** I expected `reduce` to be vectorized like `vectadd`, since
both are simple loops over an array.

**What happened.** At `-O2`, `vectadd` was vectorized (8 `<4 x float>`
operations in its IR), but `reduce` was not (0). The compiler's report
(`results/remarks/reduce_O2.txt`) explains why:

```
remark: loop not vectorized: cannot prove it is safe to reorder
floating-point operations; ... or by providing the compiler option '-ffast-math'.
```

**Why.** To vectorize a sum, the compiler would keep 4 separate running totals
and add them together at the end. That adds the same numbers in a different
order. With floats, the order can change the result, because floats keep only
about 7 digits and small values get rounded away:

```
16777216 + 1 + 1   = 16777216    (each +1 is rounded away)
16777216 + (1 + 1) = 16777218
```

The compiler is not allowed to change a program's result, so it keeps the
one-at-a-time loop.

**With `-ffast-math`.** This flag allows the compiler to reorder float
operations. `reduce` is then vectorized (9 `<4 x float>` operations), and its
median time drops from **0.96 ms to 0.12 ms, about 8× faster**.

**Trade-off.** The fast-math result differs in the last digits. Compared with a
`double` reference, it was not always less accurate (for 10 million elements it
was closer), but it is different and not exactly reproducible across flags.
`-ffast-math` also lets the compiler assume values are never NaN or infinity,
which can break code that checks for them. It suits workloads like graphics,
but not ones that need bit-for-bit identical results.

## Next steps

- Deeper IR analysis: instruction counts per level, `restrict` and aliasing.
- Plots of time and speedup.
- Why `matmul` is not vectorized even with `-ffast-math` (strided access to `B`).
# Kernlens
