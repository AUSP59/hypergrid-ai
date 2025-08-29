// SPDX-License-Identifier: Apache-2.0
#include <iostream>
#include <random>
#include <string>
#include <vector>
#include <sstream>
#include <chrono>
#include <thread>
#include <mutex>
#include "hypergrid/hex.hpp"
#include "hypergrid/astar.hpp"
#include "hypergrid/astar_custom.hpp"
#include "hypergrid/alt.hpp"
#include "hypergrid/dials.hpp"
#include "hypergrid/ida.hpp"

using namespace hypergrid;

int main(int argc, char** argv){
  int R=15, iters=1000, seed=1; std::string algo="astar"; int max_edge=5; int threads=1;
  for (int i=1;i<argc;i++){ std::string a=argv[i]; auto nxt=[&](int&i){return std::string(argv[++i]);};
    if (a=="--radius") R=std::stoi(nxt(i));
    else if (a=="--iters") iters=std::stoi(nxt(i));
    else if (a=="--seed") seed=std::stoi(nxt(i));
    else if (a=="--algo") algo=nxt(i);
    else if (a=="--threads") threads=std::stoi(nxt(i));
    else if (a=="--max-edge") max_edge=std::stoi(nxt(i));
  }
  auto g = make_uniform_grid(R, 1);
  std::mt19937 rng(seed);
  std::uniform_int_distribution<int> d(-R,R);
  std::cout << "idx,algo,cost,us\n";
  std::mutex mtx; std::vector<std::thread> th; int per = std::max(1, iters / threads); int idx=0;
  auto worker = [&](int starti, int endi){
    std::mt19937 lrng(seed+starti);
    for (int i=starti;i<endi;i++){
      Hex s{d(lrng), d(lrng)}, t{d(lrng), d(lrng)}; if (!g.contains(s) || !g.contains(t)) { --i; continue; }
      auto t0 = std::chrono::steady_clock::now(); PathResult res;
      if (algo=="astar"){ res = astar(g, s, t); }
      else if (algo=="alt"){ auto S=build_landmarks(g, 6); auto h=[&](Hex x){return S.h(x,t);}; res = astar_custom(g,s,t,h); }
      else if (algo=="dials"){ res = dials_shortest_path(g, s, t, max_edge); }
      else if (algo=="ida"){ res = ida_star(g, s, t).res; }
      else if (algo=="bfs"){ res = bfs_unit_cost(g, s, t); }
      else if (algo=="rbfs"){ res = rbfs_search(g, s, t).res; }
      else { res = astar(g, s, t); }
      auto t1 = std::chrono::steady_clock::now(); auto us = std::chrono::duration_cast<std::chrono::microseconds>(t1-t0).count();
      std::lock_guard<std::mutex> lk(mtx); std::cout << i << "," << algo << "," << (res.found? res.cost : -1) << "," << us << "\n";
    }
  };
  for (int ti=0;ti<threads; ++ti){ int s = ti*per; int e = (ti==threads-1)? iters : (ti+1)*per; th.emplace_back(worker, s, e); }
  for (auto& tth : th) tth.join();
  return 0;
    Hex s{d(rng), d(rng)}, t{d(rng), d(rng)};
    if (!g.contains(s) || !g.contains(t)) { --i; continue; }
    auto t0 = std::chrono::steady_clock::now();
    PathResult res;
    if (algo=="astar"){ res = astar(g, s, t); }
    else if (algo=="alt"){ auto S=build_landmarks(g, 6); auto h=[&](Hex x){return S.h(x,t);}; res = astar_custom(g,s,t,h); }
    else if (algo=="dials"){ res = dials_shortest_path(g, s, t, max_edge); }
    else if (algo=="ida"){ res = ida_star(g, s, t).res; }
    else { res = astar(g, s, t); }
    auto t1 = std::chrono::steady_clock::now();
    auto us = std::chrono::duration_cast<std::chrono::microseconds>(t1-t0).count();
    std::cout << i << "," << algo << "," << (res.found? res.cost : -1) << "," << us << "\n";
  }
  return 0;
}
