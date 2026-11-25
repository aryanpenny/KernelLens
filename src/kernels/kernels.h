#pragma once
extern "C" void vectadd(int n, const float* a, const float* b, float* c);
extern "C" void matmul(int n, const float* A, const float* B, float* C);
extern "C" void reduce(int n, const float* a, float* result);