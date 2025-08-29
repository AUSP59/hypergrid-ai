\
// SPDX-License-Identifier: Apache-2.0
#include <cuda_runtime.h>
#include <cstdio>

__device__ int hex_abs(int x){ return x<0? -x: x; }
__device__ int hex_distance(int q1,int r1,int q2,int r2){
  int dq = q1-q2, dr = r1-r2;
  int ds = -dq-dr;
  return max(max(hex_abs(dq), hex_abs(dr)), hex_abs(ds));
}

extern "C" __global__ void hex_distance_kernel(const int* qs, const int* rs, int qg, int rg, int* out, int n){
  int i = blockIdx.x*blockDim.x + threadIdx.x;
  if (i<n) out[i] = hex_distance(qs[i], rs[i], qg, rg);
}

extern "C" int hg_cuda_distance_demo(){
  const int N=1024;
  int *hq = new int[N], *hr = new int[N];
  for (int i=0;i<N;i++){ hq[i]=i%64; hr[i]=(i/64)%64; }
  int *dq,*dr,*do_; cudaMalloc(&dq,N*sizeof(int)); cudaMalloc(&dr,N*sizeof(int)); cudaMalloc(&do_,N*sizeof(int));
  cudaMemcpy(dq,hq,N*sizeof(int),cudaMemcpyHostToDevice);
  cudaMemcpy(dr,hr,N*sizeof(int),cudaMemcpyHostToDevice);
  hex_distance_kernel<<<(N+255)/256,256>>>(dq,dr,10,-10,do_,N);
  cudaDeviceSynchronize();
  cudaFree(dq); cudaFree(dr); cudaFree(do_);
  delete[] hq; delete[] hr;
  return 0;
}
