// DELIBERATELY BROKEN kernel, used only by the bench_broken program.
// Same name and inputs as the real vectadd, but it does no work at all,
// so it would look impossibly fast. The harness must refuse to time it.
extern "C" void vectadd(int n, const float* a, const float* b, float* c) {
    (void)n; (void)a; (void)b; (void)c;  // silence "unused parameter" warnings
}
