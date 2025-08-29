\
// SPDX-License-Identifier: Apache-2.0
#include <cuda_runtime.h>
#include <stdint.h>

extern "C" __global__
void wf_relax(const uint8_t* occ, int W, int H, int pitch,
              int* dist, int iter){
  int x = blockIdx.x*blockDim.x + threadIdx.x;
  int y = blockIdx.y*blockDim.y + threadIdx.y;
  if (x>=W || y>=H) return;
  int idx = y*pitch + x;
  if (occ[idx]) return; // obstacle

  int d = dist[idx];
  if (d<0) return; // unreachable so far

  // Hex axial neighbors projected to 2D grid offsets (approx on even-r)
  const int dx[6] = {+1, 0, -1, -1, 0, +1};
  const int dy[6] = {0, +1, +1, 0, -1, -1};
  for (int k=0;k<6;++k){
    int nx = x + dx[k], ny = y + dy[k];
    if (nx<0||ny<0||nx>=W||ny>=H) continue;
    int nidx = ny*pitch + nx;
    if (occ[nidx]) continue;
    int nd = d + 1;
    atomicMin(&dist[nidx], nd);
  }
}
