// SPDX-License-Identifier: Apache-2.0
#include <stdexcept>
#include "hypergrid/hex.hpp"
#include "hypergrid/astar.hpp"
#include "hypergrid/bfs.hpp"
using namespace hypergrid;
static void run_bfs_equiv(){
  auto g = make_uniform_grid(3,1);
  auto a = astar(g, {0,0}, {3,-3});
  auto b = bfs_unit_cost(g, {0,0}, {3,-3});
  if (!a.found || !b.found || a.cost != b.cost) throw std::runtime_error("BFS vs A* mismatch on unit-cost grid");
}
struct _auto_bfs { _auto_bfs(){ run_bfs_equiv(); } } _inst_bfs;
