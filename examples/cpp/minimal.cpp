// SPDX-License-Identifier: Apache-2.0
#include <iostream>
#include "hypergrid/hex.hpp"
#include "hypergrid/astar.hpp"
using namespace hypergrid;
int main(){
  auto g = make_uniform_grid(3,1);
  auto r = astar(g, {0,0}, {3,-3});
  std::cout << (r.found? "found":"not-found") << " cost=" << r.cost << "\n";
  return r.found? 0:1;
}
