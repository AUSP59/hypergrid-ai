// SPDX-License-Identifier: Apache-2.0
#include <stdexcept>
#include "hypergrid/hex.hpp"
#include "hypergrid/astar.hpp"
#include "hypergrid/ida.hpp"
using namespace hypergrid;
static void run_ida_equiv(){
  auto g = make_uniform_grid(2,1);
  auto a = astar(g, {0,0}, {2,-2});
  auto i = ida_star(g, {0,0}, {2,-2}).res;
  if (!a.found || !i.found || a.cost != i.cost) throw std::runtime_error("IDA* vs A* cost mismatch");
}
struct _auto_ida { _auto_ida(){ run_ida_equiv(); } } _inst_ida;
