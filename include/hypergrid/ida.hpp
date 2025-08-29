// SPDX-License-Identifier: Apache-2.0
#pragma once
#include "hex.hpp"
#include <limits>
#include <unordered_map>

namespace hypergrid {

struct IDAStats { size_t expansions=0; int bound=0; };
struct IDAResult { PathResult res; IDAStats stats; };

namespace detail {
inline int ida_search(const Grid& g, Hex cur, Hex goal, int gcost, int bound,
                      std::unordered_map<Hex,int,HexHasher,HexEq>& best,
                      std::vector<Hex>& stack, PathResult& out){
  int f = gcost + hex_distance(cur, goal);
  if (f > bound) return f;
  if (cur == goal){ out.found=true; out.cost=gcost; out.path=stack; return -1; }
  int min_over = std::numeric_limits<int>::max();
  for (auto n : neighbors(cur)){
    if (!g.contains(n) || g.at(n).blocked) continue;
    int ng = gcost + g.at(n).terrain_cost;
    auto it = best.find(n);
    if (it!=best.end() && ng >= it->second) continue;
    best[n]=ng;
    stack.push_back(n);
    int t = ida_search(g, n, goal, ng, bound, best, stack, out);
    if (t == -1) return -1;
    if (t < min_over) min_over = t;
    stack.pop_back();
  }
  return min_over;
}
} // namespace detail

inline IDAResult ida_star(const Grid& g, Hex start, Hex goal){
  IDAResult R; R.res.found=false; R.res.cost=0;
  if (!g.contains(start) || !g.contains(goal)) return R;
  if (g.at(start).blocked || g.at(goal).blocked) return R;
  int bound = hex_distance(start, goal);
  std::unordered_map<Hex,int,HexHasher,HexEq> best; best.reserve(1024);
  std::vector<Hex> stack; stack.push_back(start);
  for(;;){
    PathResult tmp; tmp.found=false;
    int t = detail::ida_search(g, start, goal, 0, bound, best, stack, tmp);
    R.stats.bound = bound;
    if (t == -1){ R.res = std::move(tmp); return R; }
    if (t == std::numeric_limits<int>::max()) return R;
    bound = t;
  }
}

} // namespace hypergrid
