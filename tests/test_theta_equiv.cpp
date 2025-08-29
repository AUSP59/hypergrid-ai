// SPDX-License-Identifier: Apache-2.0
#include <stdexcept>
#include "hypergrid/hex.hpp"
#include "hypergrid/astar.hpp"
#include "hypergrid/theta.hpp"
using namespace hypergrid;
static void run_theta(){
  auto g = make_uniform_grid(3,1);
  auto a = astar(g, {0,0}, {3,-3});
  auto t = theta_star(g, {0,0}, {3,-3});
  if (!a.found || !t.found || a.cost != t.cost) throw std::runtime_error("Theta* != A* on uniform grid");
}
struct _auto_theta { _auto_theta(){ run_theta(); } } _inst_theta;
