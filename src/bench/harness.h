#pragma once
#include <algorithm>
#include <cmath>
#include <cstdio>
#include <vector>

// Summary of the measured run times, all in nanoseconds.
struct Stats {
    double min, median, mean, stddev;
};

// Takes the list by value (a copy) because sorting would change the caller's list.
inline Stats compute_stats(std::vector<double> t) {
    std::sort(t.begin(), t.end());
    size_t n = t.size();

    Stats s;
    s.min = t[0];
    // Middle value; with an even count, the average of the two middle values.
    s.median = (n % 2 == 1) ? t[n / 2] : (t[n / 2 - 1] + t[n / 2]) / 2.0;

    double sum = 0;
    for (double x : t) sum += x;
    s.mean = sum / n;

    double sq = 0;
    for (double x : t) sq += (x - s.mean) * (x - s.mean);
    s.stddev = std::sqrt(sq / (n - 1));  // n - 1: "sample" standard deviation

    return s;
}

// CSV goes to the terminal; save it with:  ./build/bench > results/csv/name.csv
inline void print_csv_header() {
    std::printf("kernel,flags,n,runs,min_ns,median_ns,mean_ns,stddev_ns\n");
}

inline void print_csv_row(const char* kernel, const char* flags, int n, int runs,
                          const Stats& s) {
    std::printf("%s,%s,%d,%d,%.0f,%.0f,%.0f,%.0f\n",
                kernel, flags, n, runs, s.min, s.median, s.mean, s.stddev);
}
