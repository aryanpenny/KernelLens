cmake_minimum_required(VERSION 3.20)
project(KernelLens CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# The whole project studies Clang/LLVM output, so refuse other compilers.
if(NOT CMAKE_CXX_COMPILER_ID MATCHES "Clang")
  message(FATAL_ERROR "Use Clang: cmake -B build -DCMAKE_CXX_COMPILER=clang++")
endif()

# Flags for the KERNEL files only, e.g. "-O0", "-O3" or "-O2 -ffast-math".
# Everything else is always built at -O2, so only the kernels change between builds.
set(KERNEL_FLAGS "-O2" CACHE STRING "Compiler flags for the kernel files")
separate_arguments(KERNEL_FLAGS_LIST UNIX_COMMAND "${KERNEL_FLAGS}")

# Kernels: compiled with KERNEL_FLAGS.
add_library(kernels STATIC
  src/kernels/vectadd.cpp
  src/kernels/reduce.cpp
  src/kernels/matmul.cpp
)
target_compile_options(kernels PRIVATE ${KERNEL_FLAGS_LIST})

# Correctness check: references + test code at fixed -O2, linked to the kernels.
add_executable(check
  src/verify/check.cpp
  src/verify/reference.cpp
)
target_compile_options(check PRIVATE -O2 -Wall)
target_link_libraries(check PRIVATE kernels)

# Benchmark: harness at fixed -O2, linked to the kernels.
# KERNEL_FLAGS_STR lets main.cpp write the real kernel flags into the CSV.
add_executable(bench src/bench/main.cpp src/verify/reference.cpp)
target_compile_options(bench PRIVATE -O2 -Wall)
target_compile_definitions(bench PRIVATE KERNEL_FLAGS_STR="${KERNEL_FLAGS}")
target_link_libraries(bench PRIVATE kernels)

# Harness self-test: the same main.cpp, but linked to a vectadd that does nothing.
# Expected result: "vectadd: FAIL, not timing" and no CSV line.
add_executable(bench_broken
  src/bench/main.cpp
  src/verify/reference.cpp
  src/bench/broken_vectadd.cpp
  src/kernels/reduce.cpp   # real reduce and matmul: only vectadd is broken
  src/kernels/matmul.cpp
)
target_compile_options(bench_broken PRIVATE -O2 -Wall)
target_compile_definitions(bench_broken PRIVATE KERNEL_FLAGS_STR="broken")
 