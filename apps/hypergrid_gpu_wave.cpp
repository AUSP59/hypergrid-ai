\
// SPDX-License-Identifier: Apache-2.0
#include <iostream>
#include <vector>
#include <string>
#include <sstream>
#include <fstream>
#include <algorithm>
#include <cuda_runtime.h>

static std::string slurp(const std::string& p){
  std::ifstream f(p, std::ios::binary); if(!f) throw std::runtime_error("cannot open "+p);
  return std::string((std::istreambuf_iterator<char>(f)), {});
}

extern "C" void wf_relax(const uint8_t* occ, int W, int H, int pitch, int* dist, int iter);

int main(int argc, char** argv){
  if (argc<5){
    std::cerr<<"Usage: hypergrid-gpu-wave <W> <H> <start_x,start_y> <goal_x,goal_y> [iters=1024]\n";
    return 2;
  }
  int W = std::atoi(argv[1]), H = std::atoi(argv[2]);
  int sx=0, sy=0, gx=W-1, gy=H-1;
  { std::string s = argv[3]; auto c=s.find(','); sx=std::atoi(s.substr(0,c).c_str()); sy=std::atoi(s.substr(c+1).c_str()); }
  { std::string s = argv[4]; auto c=s.find(','); gx=std::atoi(s.substr(0,c).c_str()); gy=std::atoi(s.substr(c+1).c_str()); }
  int iters = (argc>5)? std::atoi(argv[5]) : 1024;

  // simple empty occupancy
  std::vector<uint8_t> occ(W*H, 0);
  std::vector<int> dist(W*H, 1e9);
  dist[sy*W + sx] = 0;

  uint8_t *docc=nullptr; int *dd=nullptr;
  cudaMalloc(&docc, W*H); cudaMemcpy(docc, occ.data(), W*H, cudaMemcpyHostToDevice);
  cudaMalloc(&dd, W*H*sizeof(int)); cudaMemcpy(dd, dist.data(), W*H*sizeof(int), cudaMemcpyHostToDevice);
  dim3 B(16,16), G((W+15)/16, (H+15)/16);
  for (int i=0;i<iters;++i) wf_relax<<<G,B>>>(docc, W, H, W, dd, i);
  cudaDeviceSynchronize();
  cudaMemcpy(dist.data(), dd, W*H*sizeof(int), cudaMemcpyDeviceToHost);
  cudaFree(docc); cudaFree(dd);

  std::cout<<"goal_dist="<<dist[gy*W+gx]<<"\n";
  return 0;
}
