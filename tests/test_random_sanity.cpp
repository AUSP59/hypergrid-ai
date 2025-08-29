\
// SPDX-License-Identifier: Apache-2.0
#include "hypergrid/map_io.hpp"
#include "hypergrid/astar.hpp"
#include <random>
#include <cassert>
int main(){
  using namespace hypergrid;
  std::mt19937 rng(123);
  for (int tc=0; tc<100; ++tc){
    int W=10, H=10;
    std::vector<std::string> lines; lines.push_back("W=10 H=10");
    for (int y=0;y<H;y++){ std::string row(W,'.'); lines.push_back(row); }
    auto g = load_map_from_lines(lines);
    int sq = rng()%3, sr = rng()%3, gq = 5 + rng()%3, gr = -5 + rng()%3;
    auto r = astar(g, Hex{sq,sr}, Hex{gq,gr});
    (void)r;
  }
  return 0;
}
