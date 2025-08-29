// SPDX-License-Identifier: Apache-2.0
#include <stdexcept>
#include "hypergrid/hex.hpp"
#include "hypergrid/td_astar.hpp"
using namespace hypergrid;
static void run_td_wait(){
  auto g = make_uniform_grid(2,1);
  auto td = td_astar(g, {0,0}, {0,0}, 10, 0, [](Hex,int){return 0;}, /*allow_wait=*/true);
  if (!td.base.found || td.base.cost != 0) throw std::runtime_error("wait shouldn't change trivial path");
}
struct _auto_tdw { _auto_tdw(){ run_td_wait(); } } _inst_tdw;
