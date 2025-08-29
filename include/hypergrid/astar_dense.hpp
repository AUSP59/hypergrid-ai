// SPDX-License-Identifier: Apache-2.0
#pragma once
#include "hex.hpp"
#include <queue>
#include <vector>
#include <limits>

namespace hypergrid {

inline PathResult astar_dense(const Grid& g, Hex start, Hex goal, double weight=1.0, size_t max_expansions=0){
  if (!g.contains(start) || !g.contains(goal)) return {{},0,false};
  if (g.at(start).blocked || g.at(goal).blocked) return {{},0,false};

  const int R = g.radius;
  const int NQ = 2*R + 1;
  auto idx=[&](Hex h){ return (h.q + R)*NQ + (h.r + R); };
  auto inb=[&](Hex h){ return g.contains(h) && !g.at(h).blocked; };

  const int INF = std::numeric_limits<int>::max()/4;
  std::vector<int> gscore(NQ*NQ, INF);
  std::vector<Hex> parent(NQ*NQ, Hex{0,0});
  struct Node{ Hex h; int g; int f; };
  auto cmp = [](const Node& a, const Node& b){ return a.f > b.f || (a.f==b.f && (a.g < b.g)); };
  std::priority_queue<Node, std::vector<Node>, decltype(cmp)> open(cmp);

  gscore[idx(start)] = 0;
  int hf0 = int(weight * hex_distance(start, goal));
  open.push({start, 0, hf0});
  size_t pops=0;

  while(!open.empty()){
    if (max_expansions && pops>=max_expansions) return {{},0,false};
    Node cur = open.top(); open.pop(); ++pops;
    if (cur.h == goal){
      std::vector<Hex> path; Hex p=goal;
      while (!(p==start)){ path.push_back(p); p = parent[idx(p)]; }
      path.push_back(start); std::reverse(path.begin(), path.end());
      return {path, gscore[idx(goal)], true};
    }
    for (auto n : neighbors(cur.h)){
      if (!inb(n)) continue;
      int ng = gscore[idx(cur.h)] + g.at(n).terrain_cost;
      int &gn = gscore[idx(n)];
      if (ng < gn){
        gn = ng; parent[idx(n)] = cur.h;
        int hf = int(weight * hex_distance(n, goal));
        open.push({n, ng, ng + hf});
      }
    }
  }
  return {{},0,false};
}

} // namespace hypergrid
