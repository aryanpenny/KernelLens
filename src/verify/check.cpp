#include<vector>
#include<random>
#include<cmath>
#include<cstdio>
#include "../kernels/kernels.h"

void vectadd_ref(int n, const float* a, const float* b, float* c);
void reduce_ref (int n, const float* a, double* result);
void matmul_ref (int n, const float* A, const float* B, float* C);

int main(){
    std::mt19937 gen(42);
    std::uniform_real_distribution<float> dist(-0.1f, 0.1f);
    
    bool all_passed = true;
    const float tol = 1e-4;

    {
        int n = 1000;
        std::vector<float> a(n), b(n), c(n), c_ref(n);
        for(int i=0;i<n;i++){
            a[i]= dist(gen);
            b[i]= dist(gen);
        }    

        vectadd(n, a.data(), b.data(), c.data());;
        vectadd_ref(n,a.data(),b.data(),c_ref.data());

        bool pass = true;
        for(int i=0;i<n;i++){
            if(std::fabs(c[i]-c_ref[i]) > tol){
                pass = false;
                break;
            }
        }
        std::printf("vectadd: %s\n", pass ? "PASS" : "FAIL");
        if (!pass) all_passed = false;
    }

    {
        int n= 1000;
        std::vector<float> a(n);
        for(int i=0;i<n;i++){
            a[i]= dist(gen);
        }

        float res;
        reduce(n,a.data(), &res);
        double res_ref;
        reduce_ref(n,a.data(), &res_ref);

        bool pass = std::fabs(res-res_ref) < tol;
        std::printf("reduce: %s\n", pass ? "PASS" : "FAIL");
        if (!pass) all_passed = false;
    }

    {
        int n = 64;
        std::vector<float> a(n * n), b(n * n), c(n * n, 0.0f), c_ref(n * n, 0.0f);
        for (int i = 0; i < n * n; ++i) {
            a[i] = dist(gen);
            b[i] = dist(gen);
        }

        matmul(n,a.data(), b.data(), c.data());
        matmul_ref(n, a.data(), b.data(), c_ref.data());

        bool pass = true;
        for (int i = 0; i < n * n; ++i) {
            if (std::fabs(c[i] - c_ref[i]) > tol) {
                pass = false;
                break;
            }
        }
        std::printf("matmul: %s\n", pass ? "PASS" : "FAIL");
        if (!pass) all_passed = false;
    }

    return all_passed ? 0 : 1;
}
