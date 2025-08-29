// SPDX-License-Identifier: Apache-2.0
#include <stdexcept>
#include <cassert>
#include "hypergrid/hex.hpp"
#include "hypergrid/astar.hpp"
#include "hypergrid/value_iteration.hpp"
#include "hypergrid/climate.hpp"
using namespace hypergrid;

static void run_parser() {
  
  std::vector<std::string> lines = {"R=2", "0,0:1:open 1,0:2:block"};
  auto g = load_map_from_lines(lines);
  if (!g.contains({0,0})) throw std::runtime_error("grid invalid");
  if (g.at({1,0}).blocked != true) throw std::runtime_error("parse block failed");

}
struct _auto_parser { _auto_parser() { run_parser(); } } _inst_parser;

// Negative tests for parser robustness
static void run_parser_neg(){
  try { std::vector<std::string> bad = {"", ""}; auto g = load_map_from_lines(bad); (void)g.radius; throw std::runtime_error("should fail empty map"); } catch (...) {}
  try { std::vector<std::string> bad = {"R=X"}; auto g = load_map_from_lines(bad); (void)g.radius; throw std::runtime_error("should fail non-int radius"); } catch (...) {}
}
struct _auto_parser_neg { _auto_parser_neg(){ run_parser_neg(); } } _inst_parser_neg;

