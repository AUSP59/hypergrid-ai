// SPDX-License-Identifier: Apache-2.0
#include <stdexcept>
#include <cassert>
#include "hypergrid/hex.hpp"
#include "hypergrid/astar.hpp"
#include "hypergrid/value_iteration.hpp"
#include "hypergrid/climate.hpp"
using namespace hypergrid;

static void run_value_iteration() {
  
  auto g = make_uniform_grid(1, 1);
  auto pr = value_iteration(g, 0.9, 1e-4);
  if (pr.value.empty()) throw std::runtime_error("no values");

}
struct _auto_value_iteration { _auto_value_iteration() { run_value_iteration(); } } _inst_value_iteration;
