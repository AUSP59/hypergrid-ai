// SPDX-License-Identifier: Apache-2.0
#include <stdexcept>
#include "hypergrid/hex.hpp"
#include "hypergrid/astar.hpp"
#include "hypergrid/astar_turn.hpp"
using namespace hypergrid;
static void run_turnaware(){
  auto g = make_uniform_grid(3,1);
  auto a = astar(g, {0,0}, {3,-3});
  auto t = astar_turn(g, {0,0}, {3,-3}, 0);
  if (!a.found || !t.base.found || a.cost != t.base.cost) throw std::runtime_error("turn-aware != A* when penalty=0");
}
struct _auto_ta { _auto_ta(){ run_turnaware(); } } _inst_ta;
