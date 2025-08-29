\
// SPDX-License-Identifier: Apache-2.0
#include <stdexcept>
#include "hypergrid/hex.hpp"
#include "hypergrid/cbs.hpp"
using namespace hypergrid;
static void run_cbs(){
  auto g = make_uniform_grid(2,1);
  std::vector<Agent> A = { Agent{Hex{0,0}, Hex{1,-1}}, Agent{Hex{1,-1}, Hex{0,0}} };
  auto R = cbs_solve(g, A, /*t0=*/0, /*allow_wait=*/true, /*max_nodes=*/1000);
  if (!R.found) throw std::runtime_error("CBS failed to find swap solution");
  if (R.paths.size()!=2) throw std::runtime_error("CBS wrong number of paths");
}
struct _auto_cbs { _auto_cbs(){ run_cbs(); } } _inst_cbs;
