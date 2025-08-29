// SPDX-License-Identifier: Apache-2.0
#pragma once
#include "hex.hpp"
#include <queue>
#include <unordered_map>
#include <chrono>

namespace hypergrid {

inline PathResult astar_with_time_budget(const Grid& g, Hex start, Hex goal, double weight, int64_t time_budget_ms){
  using clock = std::chrono::steady_clock;
  auto t0 = clock::now();
  if (!g.contains(start) || !g.contains(goal)) return {{},0,false};
  if (g.at(start).blocked || g.at(goal).blocked) return {{},0,false};
  struct Node { Hex h; int g; int f; };
  auto cmp = [](const Node& a, const Node& b){ return a.f > b.f; };
  std::priority_queue<Node, std::vector<Node>, decltype(cmp)> open(cmp);
  std::unordered_map<Hex,int,HexHasher,HexEq> gscore;
  std::unordered_map<Hex,Hex,HexHasher,HexEq> parent;
  gscore[start]=0; open.push({start,0,int(weight*hex_distance(start,goal))});
  while(!open.empty()){
    if (std::chrono::duration_cast<std::chrono::milliseconds>(clock::now()-t0).count() > time_budget_ms) return {{},0,false};
    Node cur = open.top(); open.pop();
    if (cur.h == goal){
      std::vector<Hex> path; Hex p=goal; int cost=gscore[goal];
      while(!(p==start)){ path.push_back(p); p=parent[p]; }
      path.push_back(start); std::reverse(path.begin(), path.end());
      return {path, cost, true};
    }
    for (auto n : neighbors(cur.h)){
      if (!g.contains(n) || g.at(n).blocked) continue;
      int ng = gscore[cur.h] + g.at(n).terrain_cost;
      auto it = gscore.find(n);
      if (it==gscore.end() || ng < it->second){
        gscore[n]=ng; parent[n]=cur.h;
        int hf = int(weight * hex_distance(n, goal));
        open.push({n, ng, ng + hf});
      }
    }
  }
  return {{},0,false};
}

} // namespace hypergrid
