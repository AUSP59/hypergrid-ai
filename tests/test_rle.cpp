// SPDX-License-Identifier: Apache-2.0
#include <stdexcept>
#include <sstream>
#include "hypergrid/hex.hpp"
#include "hypergrid/map_io.hpp"
using namespace hypergrid;
static void run_rle_roundtrip(){
  auto g = make_uniform_grid(2,1);
  g.at({1,0}).terrain_cost = 3;
  g.at({-1,1}).blocked = true;
  auto txt = save_map_rle(g);
  std::istringstream iss(txt);
  std::vector<std::string> lines; std::string s;
  while (std::getline(iss,s)) lines.push_back(s);
  auto g2 = load_map_rle_from_lines(lines);
  for (int r=-g.radius;r<=g.radius;++r)
    for (int q=-g.radius;q<=g.radius;++q){
      Hex h{q,r}; if (!g.contains(h)) continue;
      if (g.at(h).terrain_cost != g2.at(h).terrain_cost ||
          g.at(h).blocked != g2.at(h).blocked) throw std::runtime_error("rle mismatch");
    }
}
struct _auto_rle { _auto_rle(){ run_rle_roundtrip(); } } _inst_rle;
