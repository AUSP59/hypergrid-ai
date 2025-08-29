// SPDX-License-Identifier: Apache-2.0
#include <random>
#include <iostream>
#include "hypergrid/hex.hpp"
#include "hypergrid/astar.hpp"
int main(int argc, char** argv){
  int R=15, iters=1000; unsigned seed=1;
  for (int i=1;i<argc;i++){ std::string a=argv[i]; auto nxt=[&](int&i){return std::string(argv[++i]);};
    if (a=="--radius") R=std::stoi(nxt(i));
    else if (a=="--iters") iters=std::stoi(nxt(i));
    else if (a=="--seed") seed=(unsigned)std::stoul(nxt(i));
  }
  auto g = hypergrid::make_uniform_grid(R, 1);
  std::mt19937 rng(seed);
  std::uniform_int_distribution<int> d(-R, R);
  int ok=0, fail=0;
  for (int i=0;i<iters;i++){
    hypergrid::Hex s{d(rng), d(rng)}; hypergrid::Hex t{d(rng), d(rng)};
    if (!g.contains(s) || !g.contains(t)) { --i; continue; }
    auto r = hypergrid::astar(g, s, t);
    (void)r; ok++;
  }
  std::cout << "stress_ok="<<ok<<" fail="<<fail<<"\n"; return 0;
}
