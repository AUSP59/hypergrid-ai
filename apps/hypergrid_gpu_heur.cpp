\
// SPDX-License-Identifier: Apache-2.0
#include <iostream>
#include <vector>
#include <string>
#include <sstream>
#include <cstdlib>
#include <cstring>
extern "C" void hex_heuristic_batch(const int32_t* q, const int32_t* r, int32_t gq, int32_t gr, int32_t* out, int n);

int main(int argc, char** argv){
  if (argc<2){ std::cerr<<"Usage: hypergrid-gpu-heur <gq,gr>  (reads q r per line from stdin, prints distances)\\n"; return 2; }
  int gq=0, gr=0; {
    std::string s=argv[1]; auto c=s.find(','); if (c==std::string::npos){ std::cerr<<"expected gq,gr\\n"; return 2; }
    gq = std::atoi(s.substr(0,c).c_str()); gr = std::atoi(s.substr(c+1).c_str());
  }
  std::vector<int32_t> Q,R;
  for (std::string line; std::getline(std::cin,line);){
    if (line.empty()) continue; std::istringstream is(line); int q,r; if(!(is>>q>>r)) continue; Q.push_back(q); R.push_back(r);
  }
  int n = (int)Q.size(); if (n==0){ return 0; }
  std::vector<int32_t> out(n,0);
  // Allocate on device
  int32_t *dq=nullptr,*dr=nullptr,*do_=nullptr;
  cudaMalloc(&dq,n*sizeof(int32_t)); cudaMalloc(&dr,n*sizeof(int32_t)); cudaMalloc(&do_,n*sizeof(int32_t));
  cudaMemcpy(dq,Q.data(),n*sizeof(int32_t),cudaMemcpyHostToDevice);
  cudaMemcpy(dr,R.data(),n*sizeof(int32_t),cudaMemcpyHostToDevice);
  int B=256; int G=(n+B-1)/B;
  hex_heuristic_batch<<<G,B>>>(dq,dr,gq,gr,do_,n);
  cudaDeviceSynchronize();
  cudaMemcpy(out.data(),do_,n*sizeof(int32_t),cudaMemcpyDeviceToHost);
  cudaFree(dq); cudaFree(dr); cudaFree(do_);
  for (int i=0;i<n;++i) std::cout<<out[i]<<"\n";
  return 0;
}
