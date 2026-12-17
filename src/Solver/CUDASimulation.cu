#include "../Common.hpp"
#include "../Utils/helper_cuda.h"
#include "CUDASimulation.hpp"

__global__ void JacobiMethod_k(int NX, int NY, const float *d_p,
                               float *d_new_p) {
  float p;
  float d = 1.0f / 4.0f;
  int IOFF = 1;
  int JOFF = NX;

  int i = threadIdx.x + blockIdx.x * blockDim.x;
  int j = threadIdx.y + blockIdx.y * blockDim.y;
  int idx = i + j * NX;

  if (i >= 0 && i <= NX - 1 && j >= 0 && j <= NY - 1) {
    if (i == 0 || i == NX - 1 || j == 0 || j == NY - 1) {
      p = d_p[idx]; // Dirichlet b.c.'s
    } else {
      p = (d_p[idx - IOFF] + d_p[idx + IOFF] + d_p[idx - JOFF] +
           d_p[idx + JOFF]) *
          d;
    }
    d_new_p[idx] = p;
  }
}

extern "C" void JacobiMethod(unsigned int NX, unsigned int NY, float *d_p, float *d_new_p,
                             const int iters, unsigned int BLOCK_X, unsigned int BLOCK_Y) {
  dim3 grid{1 + (NX - 1) / BLOCK_X, 1 + (NY - 1) / BLOCK_Y};
  dim3 tids{BLOCK_X, BLOCK_Y};
  for (int i = 0; i < iters; i++) {
    JacobiMethod_k<<<grid, tids>>>(NX, NY, d_p, d_new_p);
    getLastCudaError("JacobiMethod failed!");
    std::swap(d_p, d_new_p);
  }
}

void JacobiMethodCPUIter(const int NX, const int NY, const float *d_p,
                         float *d_new_p) {
  float p;
  float d = 1.0f / 4.0f;
  int IOFF = 1;
  int JOFF = NX;

  for (int i = 0; i < NX; i++) {
    for (int j = 0; j < NY; j++) {
      size_t idx = i + j * NX;

      // boundary condition
      if (i == 0 || i == NX - 1 || j == 0 || j == NY - 1) {
        p = d_p[idx];
      } else {
        p = (d_p[idx - IOFF] + d_p[idx + IOFF] + d_p[idx - JOFF] +
             d_p[idx + JOFF]) *
            d;
      }

      d_new_p[idx] = p;
    }
  }
}

void JacobiMethodCPU(const int NX, const int NY, float *d_p, float *d_new_p,
                     const int iters) {
  for (int i = 0; i < iters; i++) {
    JacobiMethodCPUIter(NX, NY, d_p, d_new_p);
    std::swap(d_p, d_new_p);
  }
}
