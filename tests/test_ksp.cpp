// SPDX-License-Identifier: Apache-2.0
#include <stdexcept>
#include <set>
#include "hypergrid/hex.hpp"
#include "hypergrid/ksp.hpp"
using namespace hypergrid;
static void run_ksp(){
  auto g = make_uniform_grid(3,1);
  auto K = k_shortest_paths(g, {0,0}, {3,-3}, 3);
  if (K.empty()) throw std::runtime_error("ksp empty");
  int last = -1; std::set<std::string> seen;
  for (auto &p : K){
    if (last!=-1 && p.cost < last) throw std::runtime_error("ksp not nondecreasing");
    last = p.cost;
    std::string s; for (auto h : p.path){ s += std::to_string(h.q)+","+std::to_string(h.r)+";"; }
    if (!seen.insert(s).second) throw std::runtime_error("ksp duplicate path");
  }
}
struct _auto_ksp { _auto_ksp(){ run_ksp(); } } _inst_ksp;
