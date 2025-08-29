// SPDX-License-Identifier: Apache-2.0
#include <stdexcept>
#include <vector>
#include "hypergrid/hex.hpp"
#include "hypergrid/astar_multi.hpp"
using namespace hypergrid;
static void run_multigoal(){
  auto g = make_uniform_grid(3,1);
  std::vector<Hex> goals = {{2,-2}, {3,-1}, {-3,3}};
  auto m = astar_nearest_goal(g, {0,0}, goals, 1.0, 0);
  if (!m.path.found) throw std::runtime_error("multi-goal no path");
  bool in=false; for (auto& t: goals) if (t.q==m.goal_reached.q && t.r==m.goal_reached.r) in=true;
  if (!in) throw std::runtime_error("reached goal not in set");
}
struct _auto_mg { _auto_mg(){ run_multigoal(); } } _inst_mg;
