\
// SPDX-License-Identifier: Apache-2.0
#include <cstdint>
#include <cstddef>
#include "hypergrid/hex.hpp"
#include "hypergrid/astar.hpp"

extern "C" int LLVMFuzzerTestOneInput(const uint8_t *Data, size_t Size) {
  if (Size < 8) return 0;
  int N = (Data[0] % 3) + 2;
  int R = (Data[1] % 3) + 1;
  auto g = hypergrid::make_uniform_grid(N,R);
  int s1 = (int)((Data[2]%N) - N/2);
  int s2 = (int)((Data[3]%R) - R/2);
  int t1 = (int)((Data[4]%N) - N/2);
  int t2 = (int)((Data[5]%R) - R/2);
  auto r = hypergrid::astar(g, {s1,s2}, {t1,t2});
  (void)r;
  return 0;
}
