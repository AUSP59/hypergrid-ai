\
// SPDX-License-Identifier: Apache-2.0
#include <stdexcept>
#include "hypergrid/hex.hpp"
#include "hypergrid/sipp.hpp"
using namespace hypergrid;
static void run_sipp(){
  auto g = make_uniform_grid(3,1);
  std::map<Hex,SIPPCell,HexLess> cells;
  // block target at t in [0,1], open afterwards
  SIPPCell c; c.safe.push_back({2,100}); cells[{3,-3}] = c;
  auto R = sipp_plan(g, {0,0}, {3,-3}, 0, cells, true);
  if (!R.base.found || R.base.cost < 2) throw std::runtime_error("SIPP unexpected result");
}
struct _auto_sipp { _auto_sipp(){ run_sipp(); } } _inst_sipp;
