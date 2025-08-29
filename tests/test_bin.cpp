// SPDX-License-Identifier: Apache-2.0
#include <stdexcept>
#include <vector>
#include "hypergrid/hex.hpp"
#include "hypergrid/map_io.hpp"
using namespace hypergrid;
static void run_bin_roundtrip(){
  auto g = make_uniform_grid(2,1);
  g.at({1,0}).terrain_cost = 5; g.at({0,1}).blocked = true;
  auto v = save_map_bin(g);
  auto g2 = load_map_bin(v);
  for (int r=-g.radius;r<=g.radius;++r)
    for (int q=-g.radius;q<=g.radius;++q){
      Hex h{q,r}; if (!g.contains(h)) continue;
      if (g.at(h).terrain_cost != g2.at(h).terrain_cost || g.at(h).blocked != g2.at(h).blocked) throw std::runtime_error("bin mismatch");
    }
}
struct _auto_bin { _auto_bin(){ run_bin_roundtrip(); } } _inst_bin;
