// SPDX-License-Identifier: Apache-2.0
#include <stdexcept>
#include "hypergrid/hex.hpp"
#include "hypergrid/astar.hpp"
#include "hypergrid/dijkstra.hpp"
using namespace hypergrid;
static void run_dijkstra_equiv(){
  auto g = make_uniform_grid(2,1);
  auto a = astar(g, {0,0}, {2,-2});
  auto d = dijkstra(g, {0,0}, {2,-2});
  if (!a.found || !d.found || a.cost != d.cost) throw std::runtime_error("A* vs Dijkstra cost mismatch");
}
struct _auto_djik { _auto_djik(){ run_dijkstra_equiv(); } } _inst_djik;
