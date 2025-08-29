\
// SPDX-License-Identifier: Apache-2.0
#include <cuda_runtime.h>
#include <stdint.h>
extern "C" __global__ void hex_heuristic_batch(const int32_t* q, const int32_t* r, int32_t gq, int32_t gr, int32_t* out, int n){
  int i = blockDim.x * blockIdx.x + threadIdx.x;
  if (i>=n) return;
  int dq = q[i] - gq;
  int dr = r[i] - gr;
  int ds = -(q[i]+r[i]) + (gq+gr);
  int adq = dq<0?-dq:dq, adr = dr<0?-dr:dr, ads = ds<0?-ds:ds;
  int m = adq; if (adr>m) m=adr; if (ads>m) m=ads;
  out[i] = m;
}
