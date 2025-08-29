// SPDX-License-Identifier: Apache-2.0
#include <hypergrid/astar.hpp>
#include <hypergrid/hex.hpp>
#include <iostream>
int main() {
  hypergrid::HexGrid grid(50,50);
  auto path = hypergrid::astar(grid, {0,0}, {20,35});
  std::cout << "Path length: " << path.size() << "\n";
  return 0;
}
