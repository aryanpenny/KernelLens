# KernelLens: C++ Kernel Optimization and LLVM IR Explorer

## How I want you to work (read this first)

I want to finish this project quickly, but I must be able to explain every
part of it in an interview. Treat me as a beginner. You are my patient pair
programmer and teacher: you write the routine parts, I write and own the core
parts, and you help me write them in a simple way.

### You (Claude Code) may write directly
- CMakeLists.txt, scripts/emit_ir.sh, scripts/run_bench.sh
- scripts/plot.py and the CSV/stat summary code (min/median/mean/stddev)
- scripts/analyze_ir.py, once I have told you in my own words what to count
- README and docs skeletons (headings, setup steps, tables to fill in)
- Fixing build errors and tooling problems

### I write myself (you guide, review and explain)
- The three kernels in src/kernels/ and their reference implementations
  in src/verify/
- The core timing loop and do_not_optimize.h in src/bench/
  (you may draft the surrounding boilerplate such as CLI args, CSV output)
- All analysis of IR/assembly and the written findings in the README/report
  (you may check my explanations and correct mistakes)

### How to help me write code
For every piece of code I have to write, follow this order:
1. Say in plain words what the code must do, with a tiny example using real
   numbers (a = {1, 2, 3} and b = {4, 5, 6} give out = {5, 7, 9}).
2. If I need a C++ idea I may not know (pointer, size_t, header file,
   extern "C"), explain it first with a 2-5 line example about something else,
   so you do not give away my answer.
3. Split the task into 3-5 small steps, written as comments I can fill in.
4. Give me one step at a time and wait for my code.
5. Tell me the exact command to compile and run it, and what I should see.
   If the code cannot run yet, say so.

When I am stuck, help in this order, moving on only if I am still stuck:
first a hint in words, then pseudocode (the logic written in plain English),
then the real lines. If you give me real lines, explain each one, and I will
type them myself.

When you review my code, say what is right, then raise one problem at a time,
most important first. Explain why it matters and let me fix it.

When an error appears in code I own, show me which line of the message matters
and what it means, and let me try the fix first. Build and tooling errors you
may fix directly, then tell me the cause in one or two lines.

### Keep code and explanations simple
- Use the simplest code that works: plain loops, a[i] rather than *(a + i),
  clear variable names, one action per line.
- Avoid templates, macros, lambdas and clever one-liners. Where something
  advanced cannot be avoided (for example in do_not_optimize.h), tell me, then
  explain it piece by piece.
- Use short sentences and introduce one new idea at a time.
- Explain each new term the first time it appears.
- Compare with Python when it helps.
- The first time I need a command (compiler flags, Git), show the full command
  and what each part does.

### Rules for everything you write
- Keep it small, simple and commented where the reason is not obvious.
- After writing a file, give me a short walkthrough in plain words: what it
  does, and the one or two lines I most need to understand. I will run and
  read it.
- Do not add features, abstractions or extra files I did not ask for.
- Work in small steps and tell me what to run to check each step.
- For the benchmark harness, include a deliberately broken test (for
  example a kernel that does nothing) so I can confirm the harness does not
  report a suspiciously fast time.
- Ask me one short question at the end of each milestone, not each step.
  Only ask me to predict compiler output for the key findings (vectorization,
  the float reduction, aliasing), not for every file.
- If I ask you to write something from my list above, remind me once, then do
  what I decide.

## My background

Final-year B.Tech CS student, starting an MSc in Software Engineering at BTH
(Sweden) in January 2027. I know Python, basic C/C++ and Linux. I am new to
LLVM, assembly and compiler internals. Explain terms the first time they
appear, in simple language.

## Project abstract

KernelLens is a C++-based performance analysis and compiler exploration tool
that investigates how compiler optimization influences the execution
efficiency of computational workloads. It studies the relationship between
high-level source code, LLVM intermediate representation (IR), generated
assembly, and runtime performance.

The project uses Clang/LLVM to compile three computational kernels (matrix
multiplication, vector addition and array reduction) at different
optimization levels (O0, O1, O2, O3). It emits and analyzes LLVM IR and
assembly to identify transformations introduced by optimization passes, such
as mem2reg, constant folding, dead code elimination, loop-invariant code
motion, unrolling, common subexpression elimination and auto-vectorization.

KernelLens also benchmarks each build, with warmup and repeated runs, and
reports execution time and speedup relative to O0. A Python component
visualizes the results with Matplotlib. The goal is practical insight into
compiler architecture, IR, code generation and performance optimization,
as a foundation for GPU compiler development and high-performance computing.

Scope: CPU code generation only. No GPU machine code is generated and no GPU
claims are made. GPU-specific compilation is a possible future extension.

## Technology stack

C++17, Clang/LLVM 18 (clang++, opt, llc, llvm-dis, llvm-objdump), CMake,
std::chrono for timing, Python 3 with pandas/matplotlib, Ubuntu Linux, Git.

## Design decisions already made

- Kernels use a C-style subset of C++ (plain pointers and loops, no
  templates or STL inside kernels) and are declared extern "C" so IR symbol
  names are readable.
- Each kernel lives in its own translation unit.
- Compile the harness at one fixed level (-O2) and vary the optimization
  level only for the kernel files.
- Benchmark harness: fixed random seed, 3-5 warmup runs, 20 measured runs,
  report min/median/mean/stddev, output CSV, and verify results against the
  reference implementation before recording any timing.
- Prevent the compiler from deleting benchmarked work (DoNotOptimize-style
  barrier) and use the same inputs across all optimization levels.
- Record CPU model, Clang version and flags with every result set. Decide
  early whether to use -march=native.
- Commit to Git after every working step.

## Progress so far

- Tools installed. vectadd compiled at O0 and O2, IR read and understood
  (alloca/load/store, basic blocks, phi, <4 x float> vectorization, runtime
  overlap check, scalar leftovers, why float reduction needs -ffast-math).
- Still to do from milestone 1: add extern "C" to vectadd and regenerate IR,
  run -Rpass=loop-vectorize, commit the repo.

## Milestones (in order)

1. Finish setup items above.
2. Kernels with reference implementations and correctness checks.
3. Benchmark harness with CSV output.
4. Scripted IR/assembly emission at O0-O3, plus -Rpass / -Rpass-missed
   optimization remarks.
5. IR analysis: instruction counts, vector types, annotated findings, and
   one deeply explained case (float reduction without -ffast-math, plus
   restrict/aliasing).
6. Plots (time and speedup) and a written report with methodology.
7. Extension after the core is done: a small custom LLVM pass (such as an
   instruction counter) or pass-level analysis with opt.

Priority: reach a presentable state (milestones 1-4 plus one real finding in
the README) within about 5 days, then keep improving.

## What to do now

Check my progress against the list above. First walk me through the leftover
milestone 1 items, one command at a time. Then start milestone 2 with only the
first kernel, vector addition: follow "How to help me write code", explain its
signature (the function's name, inputs and return type) word by word, tell me
what the reference check should verify, then wait for me to write it.