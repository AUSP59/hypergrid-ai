// SPDX-License-Identifier: Apache-2.0
#include <stdexcept>
#include "hypergrid/hex.hpp"
#include "hypergrid/astar.hpp"
#include "hypergrid/astar_dense.hpp"
using namespace hypergrid;
static void run_dense_equiv(){
  auto g = make_uniform_grid(3,1);
  auto a = astar(g, {0,0}, {3,-3});
  auto d = astar_dense(g, {0,0}, {3,-3}, 1.0, 0);
  if (!a.found || !d.found || a.cost != d.cost) throw std::runtime_error("dense vs hash A* cost mismatch");
}
struct _auto_dense { _auto_dense(){ run_dense_equiv(); } } _inst_dense;
