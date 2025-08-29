\
// SPDX-License-Identifier: Apache-2.0
#include <stdexcept>
#include "hypergrid/hex.hpp"
#include "hypergrid/waypoints.hpp"
using namespace hypergrid;
static void run_wpts(){
  auto g = make_uniform_grid(3,1);
  Hex s{0,0}, a{1,0}, b{2,-1}, t{3,-3};
  // Ordered: s->a->b->t
  auto R = route_ordered(g, s, {a,b}, t);
  if (!R.found) throw std::runtime_error("ordered waypoints not found");
  auto s1 = shortest_segment(g, s, a);
  auto s2 = shortest_segment(g, a, b);
  auto s3 = shortest_segment(g, b, t);
  if (R.cost != s1.cost + s2.cost + s3.cost) throw std::runtime_error("ordered cost mismatch");
  // Unordered: should pick the better of (a,b) vs (b,a)
  auto Ru = route_unordered(g, s, {a,b}, t);
  if (!Ru.found) throw std::runtime_error("unordered waypoints not found");
  int c1 = s1.cost + s2.cost + s3.cost;
  auto s1b = shortest_segment(g, s, b);
  auto s2b = shortest_segment(g, b, a);
  auto s3b = shortest_segment(g, a, t);
  int c2 = s1b.cost + s2b.cost + s3b.cost;
  int best = (c1<c2? c1:c2);
  if (Ru.cost != best) throw std::runtime_error("unordered did not pick best permutation");
}
struct _auto_wpts { _auto_wpts(){ run_wpts(); } } _inst_wpts;
