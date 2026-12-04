#include <vector>
#include <random>
#include <chrono>
#include <cstdio>
#include <cmath>
#include "../kernels/kernels.h"
#include "do_not_optimize.h"
#include "harness.h"

// Answer keys (defined in src/verify/reference.cpp)
void vectadd_ref(int n, const float* a, const float* b, float* c);
void reduce_ref (int n, const float* a, double* result);
void matmul_ref (int n, const float* A, const float* B, float* C);

// "Close enough": allowed difference grows with the size of the answer.
static bool close(double got, double want) {
    return std::fabs(got - want) <= 1e-4 * (1.0 + std::fabs(want));
}

static double elapsed_ns(std::chrono::steady_clock::time_point start,
                         std::chrono::steady_clock::time_point stop) {
    return std::chrono::duration<double, std::nano>(stop - start).count();
}

int main() {
    const int WARMUP = 3;
    const int RUNS = 20;
    std::mt19937 gen(42);
    std::uniform_real_distribution<float> dist(-1.0f, 1.0f);

    print_csv_header();

    // ---------------- VECTADD ----------------
    {
        const int n = 1000000;
        std::vector<float> a(n), b(n), c(n), c_ref(n);
        for (int i = 0; i < n; i++) { a[i] = dist(gen); b[i] = dist(gen); }

        for (int i = 0; i < WARMUP; i++) vectadd(n, a.data(), b.data(), c.data());

        // Check before timing
        vectadd_ref(n, a.data(), b.data(), c_ref.data());
        for (int i = 0; i < n; i++) {
            if (!close(c[i], c_ref[i])) {
                std::fprintf(stderr, "vectadd: FAIL, not timing\n");
                return 1;
            }
        }

        std::vector<double> times;
        for (int r = 0; r < RUNS; r++) {
            auto start = std::chrono::steady_clock::now();
            vectadd(n, a.data(), b.data(), c.data());
            do_not_optimize(c.data());
            auto stop = std::chrono::steady_clock::now();
            times.push_back(elapsed_ns(start, stop));
        }
        print_csv_row("vectadd", KERNEL_FLAGS_STR, n, RUNS, compute_stats(times));
    }

    // ---------------- REDUCE ----------------
    {
        const int n = 1000000;
        std::vector<float> a(n);
        for (int i = 0; i < n; i++) a[i] = dist(gen);

        float res = 0.0f;
        for (int i = 0; i < WARMUP; i++) reduce(n, a.data(), &res);

        // Check before timing
        double res_ref = 0.0;
        reduce_ref(n, a.data(), &res_ref);
        if (!close(res, res_ref)) {
            std::fprintf(stderr, "reduce: FAIL (got %f, want %f), not timing\n", res, res_ref);
            return 1;
        }

        std::vector<double> times;
        for (int r = 0; r < RUNS; r++) {
            auto start = std::chrono::steady_clock::now();
            reduce(n, a.data(), &res);
            do_not_optimize(&res);
            auto stop = std::chrono::steady_clock::now();
            times.push_back(elapsed_ns(start, stop));
        }
        print_csv_row("reduce", KERNEL_FLAGS_STR, n, RUNS, compute_stats(times));
    }

    // ---------------- MATMUL ----------------
    {
        const int n = 256;  // grids are n x n, stored as n*n floats
        std::vector<float> A(n * n), B(n * n), C(n * n), C_ref(n * n);
        for (int i = 0; i < n * n; i++) { A[i] = dist(gen); B[i] = dist(gen); }

        for (int i = 0; i < WARMUP; i++) matmul(n, A.data(), B.data(), C.data());

        // Check before timing
        matmul_ref(n, A.data(), B.data(), C_ref.data());
        for (int i = 0; i < n * n; i++) {
            if (!close(C[i], C_ref[i])) {
                std::fprintf(stderr, "matmul: FAIL, not timing\n");
                return 1;
            }
        }

        std::vector<double> times;
        for (int r = 0; r < RUNS; r++) {
            auto start = std::chrono::steady_clock::now();
            matmul(n, A.data(), B.data(), C.data());
            do_not_optimize(C.data());
            auto stop = std::chrono::steady_clock::now();
            times.push_back(elapsed_ns(start, stop));
        }
        print_csv_row("matmul", KERNEL_FLAGS_STR, n, RUNS, compute_stats(times));
    }

    return 0;
}