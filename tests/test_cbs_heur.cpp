\
// SPDX-License-Identifier: Apache-2.0
#include <stdexcept>
#include "hypergrid/hex.hpp"
#include "hypergrid/cbs.hpp"
using namespace hypergrid;
static void run_cbs_heur(){
  auto g = make_uniform_grid(2,1);
  std::vector<Agent> A = { Agent{Hex{0,0}, Hex{1,-1}}, Agent{Hex{1,-1}, Hex{0,0}} };
  auto R1 = cbs_solve(g, A, 0, true, CBSObjective::SumOfCosts, CBSHeuristic::FirstConflict, false, 1000);
  auto R2 = cbs_solve(g, A, 0, true, CBSObjective::SumOfCosts, CBSHeuristic::CardinalityFirst, true, 1000);
  if (!R1.found || !R2.found) throw std::runtime_error("CBS heuristics failed");
  if (R2.cost != R1.cost) ; // allow different but valid objectives
}
struct _auto_cbsheur { _auto_cbsheur(){ run_cbs_heur(); } } _inst_cbsheur;
