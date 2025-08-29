// SPDX-License-Identifier: Apache-2.0
#include <fstream>
#include <sstream>
#include <stdexcept>
#include "hypergrid/hex.hpp"
#include "hypergrid/astar.hpp"

using namespace hypergrid;

static void run_golden_path(){
  std::ifstream in("examples/map_small.txt");
  if (!in) throw std::runtime_error("missing example map");
  std::vector<std::string> lines; std::string s;
  while (std::getline(in,s)) lines.push_back(s);
  auto g = load_map_from_lines(lines);
  auto res = astar(g, {0,0}, {3,-2});
  if (!res.found) throw std::runtime_error("no path on golden");
  std::ostringstream oss;
  oss << "found=" << (res.found?"true":"false") << " cost="<<res.cost<<" path=";
  for (auto& h: res.path) oss << to_string(h) << " ";
  std::ifstream gold("tests/golden/path_map_small.txt");
  std::stringstream buf; buf << gold.rdbuf();
  if (oss.str() != buf.str()) throw std::runtime_error("golden mismatch");
}
struct _auto_golden { _auto_golden(){ run_golden_path(); } } _inst_golden;
