\
// SPDX-License-Identifier: Apache-2.0
#include "hypergrid/map_io.hpp"
#include "hypergrid/astar.hpp"
#include <cassert>
int main(){
  using namespace hypergrid;
  Grid g = load_map_from_lines({"W=3 H=3",".",".","."});
  auto r = astar(g, Hex{0,0}, Hex{1,-1});
  assert(r.found);
  return 0;
}
