\
// SPDX-License-Identifier: Apache-2.0
#include <stdexcept>
#include "hypergrid/hex.hpp"
#include "hypergrid/pgm_io.hpp"
using namespace hypergrid;
static void run_pgm_roundtrip(){
  auto g = make_uniform_grid(2,1);
  g.at({1,0}).terrain_cost = 5; g.at({0,1}).blocked = true;
  auto v = pgm_from_grid(g);
  auto img = parse_pgm(v);
  auto g2 = grid_from_pgm(img, 10);
  if (g2.at({0,1}).blocked != true) throw std::runtime_error("pgm blocked mismatch");
  if (g2.at({1,0}).terrain_cost <= 1) throw std::runtime_error("pgm cost not >1");
}
struct _auto_pgm { _auto_pgm(){ run_pgm_roundtrip(); } } _inst_pgm;
