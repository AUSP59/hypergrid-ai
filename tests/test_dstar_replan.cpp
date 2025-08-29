// SPDX-License-Identifier: Apache-2.0
#include <stdexcept>
#include "hypergrid/hex.hpp"
#include "hypergrid/astar.hpp"
#include "hypergrid/dstar_lite.hpp"
using namespace hypergrid;
static void run_dstar(){
  auto g = make_uniform_grid(3,1);
  Hex s{0,0}, t{3,-3};
  auto a = astar(g, s, t);
  DStarLite D(g, s, t);
  D.compute_shortest_path();
  auto p = D.extract_path();
  if (!a.found || !p.found || a.cost != p.cost) throw std::runtime_error("D* Lite static mismatch");
  // Block a cell on the path (if internal), then replan should increase or fail
  if (p.path.size()>2){
    Hex mid = p.path[1];
    // Simulate update; grid itself is const here; algorithm handles vertex updates only (approx test)
    D.apply_update(mid, true, 1);
    D.compute_shortest_path();
    auto p2 = D.extract_path();
    if (p2.found && p2.cost < p.cost) throw std::runtime_error("D* Lite cost did not increase after blocking");
  }
}
struct _auto_dst { _auto_dst(){ run_dstar(); } } _inst_dst;
