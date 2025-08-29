// SPDX-License-Identifier: Apache-2.0
#include <stdexcept>
#include "hypergrid/hex.hpp"
#include "hypergrid/astar.hpp"
#include "hypergrid/td_astar.hpp"
using namespace hypergrid;
static void run_tda(){
  auto g = make_uniform_grid(3,1);
  auto a = astar(g, {0,0}, {3,-3});
  auto td = td_astar(g, {0,0}, {3,-3}, 10, 0, [](Hex,int){return 0;});
  if (!a.found || !td.base.found || a.cost != td.base.cost) throw std::runtime_error("TD-A* != A* when schedule=0");
}
struct _auto_tda { _auto_tda(){ run_tda(); } } _inst_tda;
