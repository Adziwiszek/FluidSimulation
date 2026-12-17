#pragma once

#include <cuda_runtime.h>

__global__ void JacobiMethod_k(int NX, int NY, const float *d_p, float *d_new_p);

void JacobiMethodCPUIter(const int NX, const int NY, const float *d_p,
                         float *d_new_p);

void JacobiMethodCPU(const int NX, const int NY, float *d_p,
                     float *d_new_p, const int iters);
