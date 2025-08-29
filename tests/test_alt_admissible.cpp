// SPDX-License-Identifier: Apache-2.0
#include <stdexcept>
#include <random>
#include "hypergrid/hex.hpp"
#include "hypergrid/alt.hpp"
#include "hypergrid/dijkstra.hpp"

using namespace hypergrid;
static void run_alt_admissible(){
  auto g = make_uniform_grid(3, 1);
  auto S = build_landmarks(g, 4);
  std::mt19937 rng(123);
  std::uniform_int_distribution<int> d(-g.radius, g.radius);
  for (int i=0;i<50;i++){
    Hex s{d(rng), d(rng)}, t{d(rng), d(rng)};
    if (!g.contains(s) || !g.contains(t)) { --i; continue; }
    auto dd = dijkstra(g, s, t);
    if (!dd.found) continue;
    int h = S.h(s, t);
    if (h > dd.cost) throw std::runtime_error("ALT heuristic not admissible");
  }
}
struct _auto_alt { _auto_alt(){ run_alt_admissible(); } } _inst_alt;
