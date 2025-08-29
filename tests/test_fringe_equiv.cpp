// SPDX-License-Identifier: Apache-2.0
#include <stdexcept>
#include "hypergrid/hex.hpp"
#include "hypergrid/astar.hpp"
#include "hypergrid/fringe.hpp"
using namespace hypergrid;
static void run_fringe(){
  auto g = make_uniform_grid(3,1);
  auto a = astar(g, {0,0}, {3,-3});
  auto f = fringe_search(g, {0,0}, {3,-3}).first;
  if (!a.found || !f.found || a.cost != f.cost) throw std::runtime_error("Fringe != A* cost on uniform grid");
}
struct _auto_fringe { _auto_fringe(){ run_fringe(); } } _inst_fringe;
