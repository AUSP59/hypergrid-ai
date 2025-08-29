// SPDX-License-Identifier: Apache-2.0
#include <chrono>
#include <iostream>
#include "hypergrid/hex.hpp"
#include "hypergrid/astar.hpp"
#include "hypergrid/astar_custom.hpp"
#include "hypergrid/alt.hpp"

using namespace hypergrid;
int main(){
  auto g = make_uniform_grid(20, 1);
  Hex s{-20, 0}, t{20, -20};
  auto t0 = std::chrono::steady_clock::now();
  auto r1 = astar(g, s, t);
  auto t1 = std::chrono::steady_clock::now();
  auto S = build_landmarks(g, 6);
  auto h = [&](Hex x){ return S.h(x, t); };
  auto r2 = astar_custom(g, s, t, h);
  auto t2 = std::chrono::steady_clock::now();
  auto dt1 = std::chrono::duration_cast<std::chrono::microseconds>(t1-t0).count();
  auto dt2 = std::chrono::duration_cast<std::chrono::microseconds>(t2-t1).count();
  std::cout << "A* hex us="<<dt1<<"  ALT us="<<dt2<<"  costs="<<r1.cost<<","<<r2.cost<<"\n";
  return 0;
}
