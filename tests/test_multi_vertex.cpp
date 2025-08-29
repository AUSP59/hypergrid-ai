// SPDX-License-Identifier: Apache-2.0
#include <stdexcept>
#include <unordered_set>
#include "hypergrid/hex.hpp"
#include "hypergrid/td_astar.hpp"
using namespace hypergrid;
static void run_multi_vertex(){
  auto g = make_uniform_grid(3,1);
  int period=1000, t0=0;
  // Reserve start cell for agent1 path 0..arrival
  std::unordered_set<long long> occ;
  auto sched=[&](Hex h,int t){ long long k=((long long)h.q<<32)^((long long)h.r<<16)^t; return occ.count(k)?1000000:0; };
  auto a1 = td_astar(g, {0,0}, {3,-3}, period, t0, sched, true);
  // mark occupancy
  int t = t0; occ.insert(((long long)0<<32)^((long long)0<<16)^t);
  for (size_t i=1;i<a1.base.path.size();++i){ Hex n=a1.base.path[i]; t+=g.at(n).terrain_cost; occ.insert(((long long)n.q<<32)^((long long)n.r<<16)^t); }
  auto a2 = td_astar(g, {0,0}, {3,-3}, period, t0, sched, true);
  // The second agent starting at same time should be forced to wait (cost >= a1)
  if (!a1.base.found || !a2.base.found || a2.base.cost <= a1.base.cost) throw std::runtime_error("vertex reservation not enforced");
}
struct _auto_mv { _auto_mv(){ run_multi_vertex(); } } _inst_mv;
