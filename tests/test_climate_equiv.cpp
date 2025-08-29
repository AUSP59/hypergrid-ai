// SPDX-License-Identifier: Apache-2.0
#include <cmath>
#include <stdexcept>
#include "hypergrid/hex.hpp"
#include "hypergrid/climate.hpp"
using namespace hypergrid;
static void run_climate_equivalence(){
  auto g = make_uniform_grid(2, 1);
  ClimateState s;
  for (int r=-g.radius; r<=g.radius; ++r)
    for (int q=-g.radius; q<=g.radius; ++q){
      Hex h{q,r}; if (!g.contains(h) || g.at(h).blocked) continue;
      s.temp[h] = 10.0 + q + r; s.moisture[h] = 0.5 + 0.1*q;
    }
  auto a = climate_step(g, s, 0.2);
#ifdef HYPERGRID_ENABLE_PARALLEL
  auto b = climate_step_parallel(g, s, 0.2, 4);
  for (auto& kv : a.temp){ if (std::fabs(kv.second - b.temp[kv.first]) > 1e-12) throw std::runtime_error("parallel mismatch"); }
#endif
#ifdef HYPERGRID_USE_OPENMP
  auto c = climate_step_parallel_omp(g, s, 0.2);
  for (auto& kv : a.temp){ if (std::fabs(kv.second - c.temp[kv.first]) > 1e-12) throw std::runtime_error("openmp mismatch"); }
#endif
}
struct _auto_climate_equiv { _auto_climate_equiv(){ run_climate_equivalence(); } } _inst_climate_equiv;
