// SPDX-License-Identifier: Apache-2.0
#include <gtest/gtest.h>
#include <fstream>
#include <nlohmann/json.hpp>
#include <hypergrid/astar.hpp>

TEST(Golden, SmallAStar) {
  using json = nlohmann::json;
  // Build tiny deterministic case
  hypergrid::HexGrid grid(4,4);
  auto path = hypergrid::astar(grid, {0,0}, {3,3});
  json got; got["path"] = path; got["cost"] = (int)path.size()-1;
  std::ifstream f("tests/golden/astar_small.expected.json");
  ASSERT_TRUE(f.good());
  json exp = json::parse(f);
  EXPECT_EQ(exp.dump(), got.dump());
}
