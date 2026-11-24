extern "C" void matmul(int n, const float* A, const float* B, float* C) {
    for (int i = 0; i < n; i++) {             // each row of C
        for (int j = 0; j < n; j++) {         // each column of C
            float sum = 0.0f;
            for (int k = 0; k < n; k++) {     // walk along row i of A and column j of B
                sum += A[i * n + k] * B[k * n + j];
            }
            C[i * n + j] = sum;
        }
    }
}