void vectadd_ref(int n, const float* a, const float* b, float* c){
    for(int i=0;i<n;i++){
        c[i]= a[i]+b[i];
    }
}
void reduce_ref (int n, const float* a, double* result){
  double red = 0.0f;
  for(int i=0;i<n;i++){
    red = red + a[i];
  }
  *result = red;
}
void matmul_ref (int n, const float* A, const float* B, float* C){
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            double sum = 0.0f;
            for (int k = 0; k < n; k++) {
                sum += A[i * n + k] * B[k * n + j];
            }
            C[i * n + j] = sum;
        }
    }
}