#include "Utils/helper_cuda.h"

__global__ void helloCUDA_k() {
  int tid = threadIdx.x;
}

extern "C" void helloCUDA() {
  helloCUDA_k<<<1, 1>>>();
  getLastCudaError("hello world kernel failed");
}
