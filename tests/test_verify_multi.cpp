\
// SPDX-License-Identifier: Apache-2.0
#include <stdexcept>
#include "hypergrid/hex.hpp"
#include "hypergrid/verify_multi.hpp"
using namespace hypergrid;
static void run_verify(){
  auto g = make_uniform_grid(2,1);
  AgentSteps A, B;
  A.steps = { {0,0,0},{1,-1,1} };
  B.steps = { {0,1,0},{0,1,1} }; // waits elsewhere
  auto ok = verify_multi(g, {A,B}, true);
  if (!ok.ok) throw std::runtime_error("verify should pass");
  // Now make a vertex conflict
  B.steps = { {1,-1,1} };
  auto bad = verify_multi(g, {A,B}, true);
  if (bad.ok) throw std::runtime_error("verify should fail on vertex conflict");
}
struct _auto_vmulti { _auto_vmulti(){ run_verify(); } } _inst_vmulti;
