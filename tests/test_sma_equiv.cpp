// SPDX-License-Identifier: Apache-2.0
#include <stdexcept>
#include "hypergrid/hex.hpp"
#include "hypergrid/astar.hpp"
#include "hypergrid/sma.hpp"
using namespace hypergrid;
static void run_sma(){
  auto g = make_uniform_grid(3,1);
  auto a = astar(g, {0,0}, {3,-3});
  auto s = sma_star(g, {0,0}, {3,-3}, 10000).first;
  if (!a.found || !s.found || a.cost != s.cost) throw std::runtime_error("SMA* != A* with large memory");
}
struct _auto_sma { _auto_sma(){ run_sma(); } } _inst_sma;
