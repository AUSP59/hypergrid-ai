// SPDX-License-Identifier: Apache-2.0
#include "hypergrid/hex.hpp"
#include "hypergrid/astar.hpp"
#include <iostream>
int main(){
  auto g = hypergrid::make_uniform_grid(2,1);
  auto r = hypergrid::astar(g, {0,0}, {2,-2});
  std::cout << "found="<<r.found<<" cost="<<r.cost<<"\n";
  return 0;
}
