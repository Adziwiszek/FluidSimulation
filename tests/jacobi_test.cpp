#include "Common.hpp"
#include <gmock/gmock.h>
#include <gtest/gtest.h>
#include <math.h>

#include <Solver/CUDASimulation.hpp>
#include <Utils/helper_cuda.h>

extern "C" void JacobiMethod(unsigned int NX, unsigned int NY, float *d_p, float *d_new_p,
                             const int iters, unsigned int BLOCK_X, unsigned int BLOCK_Y);

template <typename T> auto isWithin(T val, T eps) {
  T lhs = val - eps;
  T rhs = val + eps;
  return testing::AllOf(testing::Ge(lhs), testing::Le(rhs));
}

TEST(MathTest, JacobiSolver) {
  int NX = 1024, NY = 1024;
  float *h_p1, *h_p2;
  float *d_p1, *d_p2;
  size_t bytes = sizeof(float) * NX * NY;
  size_t idx;
  int iters = 100;

  h_p1 = (float *)malloc(bytes);
  h_p2 = (float *)malloc(bytes);
  checkCudaErrors(cudaMalloc((void **)&d_p1, bytes));
  checkCudaErrors(cudaMalloc((void **)&d_p2, bytes));

  // initialize h_p1
  for (int j = 0; j < NY; j++) {
    for (int i = 0; i < NX; i++) {
      idx = i + j * NX;

      if (i == 0 || i == NX - 1 || j == 0 || j == NY - 1) {
        h_p1[idx] = 1.0f; // Dirichlet b.c.'s
      } else {
        h_p1[idx] = 0.0f;
      }
    }
  }

  // initialize CUDA timing
  float milli;
  cudaEvent_t start, stop;
  cudaEventCreate(&start);
  cudaEventCreate(&stop);

  // copy h_p1 to device
  checkCudaErrors(cudaMemcpy(d_p1, h_p1, bytes, cudaMemcpyDefault));

  // CPU
  cudaEventRecord(start);

  printf("Jacobi method on CPU\n");
  JacobiMethodCPU(NX, NY, h_p1, h_p2, iters);

  cudaEventRecord(stop);
  cudaEventSynchronize(stop);
  cudaEventElapsedTime(&milli, start, stop);
  printf("%d iters CPU Jacobi method: %.1f (ms)\n\n", iters, milli);


  // GPU
  cudaEventRecord(start);

  printf("Jacobi method on GPU\n");
  JacobiMethod(NX, NY, d_p1, d_p2, iters, BLOCK_X, BLOCK_Y);

  cudaEventRecord(stop);
  cudaEventSynchronize(stop);
  cudaEventElapsedTime(&milli, start, stop);
  printf("%d iters GPU Jacobi method: %.1f (ms)\n\n", iters, milli);

  // read back GPU results
  checkCudaErrors(cudaMemcpy(h_p2, d_p1, bytes, cudaMemcpyDefault));

  float err = 0.0;
  for (int j = 0; j < NY; j++) {
    for (int i = 0; i < NX; i++) {
      idx = i + j * NX;
      err += (h_p1[idx] - h_p2[idx]) * (h_p1[idx] - h_p2[idx]);
    }
  }

  float rms = sqrt(err / (float)(NX * NY));
  printf("run iters = %d\n", iters);
  printf("rms error = %f \n", rms);

  EXPECT_THAT(rms, isWithin(0.0f, 0.001f));
}
