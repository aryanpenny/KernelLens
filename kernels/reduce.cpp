extern "C" void reduce(int n, const float* a, float* result){
  float sum = 0.0f;
  for(int i=0;i<n;i++){
    sum = sum + a[i];
  }
  *result = sum;
}