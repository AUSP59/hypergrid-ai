// SPDX-License-Identifier: Apache-2.0
#include <stdexcept>
#include <set>
#include "hypergrid/hex.hpp"
#include "hypergrid/moa.hpp"
#include "hypergrid/astar.hpp"
using namespace hypergrid;
static void run_moa(){
  auto g = make_uniform_grid(3,1);
  Hex s{0,0}, t{3,-3};
  auto zero_risk = [](Hex){ return 0; };
  auto pareto = moa_pareto(g, s, t, zero_risk, 8, 4);
  if (pareto.empty()) throw std::runtime_error("moa returned empty set");
  // The best by cost should equal A* cost when risk is zero
  auto a = astar(g, s, t);
  int best_cost = pareto[0].bicost.cost;
  for (auto &p : pareto) if (p.bicost.cost < best_cost) best_cost = p.bicost.cost;
  if (!a.found || a.cost != best_cost) throw std::runtime_error("moa != astar cost when risk=0");
  // Pareto validity (no pair dominates another)
  for (size_t i=0;i<pareto.size();++i){
    for (size_t j=0;j<pareto.size();++j){
      if (i==j) continue;
      if (dominates({pareto[i].bicost.cost, pareto[i].bicost.risk}, {pareto[j].bicost.cost, pareto[j].bicost.risk}))
        throw std::runtime_error("pareto set contains dominated solution");
    }
  }
}
struct _auto_moa { _auto_moa(){ run_moa(); } } _inst_moa;
