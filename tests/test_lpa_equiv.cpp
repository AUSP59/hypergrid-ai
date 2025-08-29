// SPDX-License-Identifier: Apache-2.0
#include <stdexcept>
#include "hypergrid/hex.hpp"
#include "hypergrid/astar.hpp"
#include "hypergrid/lpa.hpp"
using namespace hypergrid;
static void run_lpa(){
  auto g = make_uniform_grid(3,1);
  Hex s{0,0}, t{3,-3};
  auto a = astar(g, s, t);
  LPAStar L(g, s, t); L.compute_shortest_path(); auto p = L.extract_path();
  if (!a.found || !p.found || a.cost != p.cost) throw std::runtime_error("LPA* static mismatch");
}
struct _auto_lpa { _auto_lpa(){ run_lpa(); } } _inst_lpa;
