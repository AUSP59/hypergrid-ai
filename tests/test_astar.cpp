// SPDX-License-Identifier: Apache-2.0
#include <stdexcept>
#include <cassert>
#include "hypergrid/hex.hpp"
#include "hypergrid/astar.hpp"
#include "hypergrid/value_iteration.hpp"
#include "hypergrid/climate.hpp"
using namespace hypergrid;

static void run_astar() {
  
  auto g = make_uniform_grid(2, 1);
  auto res = astar(g, {0,0}, {2,-2});
  if (!res.found) throw std::runtime_error("path not found");
  if (res.cost <= 0) throw std::runtime_error("bad cost");

}
struct _auto_astar { _auto_astar() { run_astar(); } } _inst_astar;

// Property: A* path is contiguous and cost is sum of terrain
static void run_prop_astar_basic(){
  auto g = make_uniform_grid(2, 1);
  auto res = astar(g, {-2,0}, {2,-2});
  if (res.found){
    int acc=0;
    for (size_t i=1;i<res.path.size();++i){
      auto prev = res.path[i-1];
      auto cur  = res.path[i];
      if (hex_distance(prev, cur)!=1) throw std::runtime_error("non-adjacent step");
      acc += g.at(cur).terrain_cost;
    }
    if (acc != res.cost) throw std::runtime_error("cost mismatch");
  }
}
struct _auto_prop_astar_basic { _auto_prop_astar_basic(){ run_prop_astar_basic(); } } _inst_prop_astar_basic;

