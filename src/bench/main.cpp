#include <vector>
#include <random>
#include <chrono>
#include <cstdio>
#include "../kernels/kernels.h"
#include "do_not_optimize.h"
#include "harness.h"

int main() {
    // --- input setup (same idea as check.cpp) ---
    const int n = 1000000;
    std::mt19937 gen(42);
    std::uniform_real_distribution<float> dist(-1.0f, 1.0f);

    std::vector<float> a(n), b(n), c(n);
    for (int i = 0; i < n; i++) {
        a[i] = dist(gen);
        b[i] = dist(gen);
    }

    std::vector<double> times;

    // --- YOUR PART ---
    for (int i = 0; i < 3; i++) {
        vectadd(n, a.data(), b.data(), c.data());
    }

   

    for (int i = 0; i < 20; i++) {
         auto start = std::chrono::steady_clock::now();
         vectadd(n, a.data(), b.data(), c.data());
         do_not_optimize(c.data());
         auto stop = std::chrono::steady_clock::now();
         double ns = std::chrono::duration<double, std::nano>(stop - start).count();
         times.push_back(ns);
         printf("%.0f ns\n", ns);
         Stats s = compute_stats(times);
         print_csv_header();
         print_csv_row("vectadd",".02", n, 20, s);
    }
   

    return 0;
}   