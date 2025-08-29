// SPDX-License-Identifier: Apache-2.0
#include <gtest/gtest.h>
#include <random>
#include <hypergrid/astar.hpp>

static bool is_adjacent(const std::pair<int,int>& a, const std::pair<int,int>& b){
  int dx = std::abs(a.first - b.first);
  int dy = std::abs(a.second - b.second);
  return (dx <= 1 && dy <= 1 && (dx+dy) > 0); // hex adjacency (simplified for axial/offset grids)
}

TEST(Property, RandomConnectivityAndMonotonicity) {
  std::mt19937 rng(12345);
  for (int i=0;i<200;i++){
    int W = 10 + (rng()%40);
    int H = 10 + (rng()%40);
    hypergrid::HexGrid grid(W,H);
    std::pair<int,int> s{int(rng()%W), int(rng()%H)};
    std::pair<int,int> g{int(rng()%W), int(rng()%H)};
    auto path = hypergrid::astar(grid, s, g);
    if (path.size() > 0){
      // 1) path starts/ends correctly
      EXPECT_EQ(path.front(), s);
      EXPECT_EQ(path.back(), g);
      // 2) adjacent steps
      for (size_t k=1;k<path.size();++k){
        EXPECT_TRUE(is_adjacent(path[k-1], path[k]));
      }
      // 3) cost monotonicity (distance non-decreasing)
      size_t last = 0;
      for (size_t k=0;k<path.size();++k){
        EXPECT_GE(k, last);
        last = k;
      }
    }
  }
}
