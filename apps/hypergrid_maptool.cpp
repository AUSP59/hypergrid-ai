// SPDX-License-Identifier: Apache-2.0
#include <iostream>
#include <random>
#include <string>
#include <vector>
#include <sstream>
#include "hypergrid/hex.hpp"

using namespace hypergrid;

int main(int argc, char** argv){
  int R=5, minc=1, maxc=3; double block_p=0.1; unsigned seed=12345;
  for (int i=1;i<argc;i++){
    std::string a=argv[i];
    auto next=[&](int &i){ if(i+1>=argc){ std::cerr<<"missing value\n"; std::exit(2);} return std::string(argv[++i]); };
    if (a=="--radius") R = std::stoi(next(i));
    else if (a=="--min-cost") minc = std::stoi(next(i));
    else if (a=="--max-cost") maxc = std::stoi(next(i));
    else if (a=="--block") block_p = std::stod(next(i));
    else if (a=="--seed") seed = (unsigned)std::stoul(next(i));
    else if (a=="--help" || a=="-h"){
      std::cout << "hypergrid-maptool --radius R [--min-cost C] [--max-cost C] [--block P] [--seed S]\n";
      return 0;
    }
  }
  std::mt19937 rng(seed);
  std::uniform_int_distribution<int> cost(minc, maxc);
  std::bernoulli_distribution block(block_p);
  std::ostringstream oss;
  oss << "R="<<R<<"\n";
  for (int r=-R; r<=R; ++r){
    for (int q=-R; q<=R; ++q){
      Hex h{q,r}; if (! (hex_distance({0,0}, h) <= R) ) continue;
      int c = cost(rng);
      bool b = block(rng);
      oss << q << "," << r << ":" << c << ":" << (b? "block" : "open") << " ";
    }
    oss << "\n";
  }
  std::cout << oss.str();
  return 0;
}
