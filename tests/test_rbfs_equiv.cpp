// SPDX-License-Identifier: Apache-2.0
#include <stdexcept>
#include "hypergrid/hex.hpp"
#include "hypergrid/astar.hpp"
#include "hypergrid/rbfs.hpp"
using namespace hypergrid;
static void run_rbfs_equiv(){
  auto g = make_uniform_grid(2,1);
  auto a = astar(g, {0,0}, {2,-2});
  auto r = rbfs_search(g, {0,0}, {2,-2}).res;
  if (!a.found || !r.found || a.cost != r.cost) throw std::runtime_error("RBFS vs A* cost mismatch");
}
struct _auto_rbfs { _auto_rbfs(){ run_rbfs_equiv(); } } _inst_rbfs;
