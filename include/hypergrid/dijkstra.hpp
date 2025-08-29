// SPDX-License-Identifier: Apache-2.0
#pragma once
#include "hex.hpp"
#include <queue>
#include <unordered_map>

namespace hypergrid {

inline PathResult dijkstra(const Grid& g, Hex start, Hex goal){
  if (!g.contains(start) || !g.contains(goal)) return {{},0,false};
  if (g.at(start).blocked || g.at(goal).blocked) return {{},0,false};
  struct Node { Hex h; int g; };
  auto cmp = [](const Node& a, const Node& b){ return a.g > b.g; };
  std::priority_queue<Node, std::vector<Node>, decltype(cmp)> pq(cmp);
  std::unordered_map<Hex,int,HexHasher,HexEq> dist;
  std::unordered_map<Hex,Hex,HexHasher,HexEq> parent;
  dist[start]=0; pq.push({start,0});
  while(!pq.empty()){
    Node cur = pq.top(); pq.pop();
    if (cur.h == goal){
      std::vector<Hex> path; Hex p = goal; int cost = dist[goal];
      while(!(p==start)){ path.push_back(p); p = parent[p]; }
      path.push_back(start); std::reverse(path.begin(), path.end());
      return {path, cost, true};
    }
    for (auto n : neighbors(cur.h)){
      if (!g.contains(n) || g.at(n).blocked) continue;
      long cand = long(dist[cur.h]) + g.at(n).terrain_cost;
      if (cand < 0 || cand > std::numeric_limits<int>::max()) continue;
      int tentative = int(cand);
      auto it = dist.find(n);
      if (it==dist.end() || tentative < it->second){
        dist[n]=tentative; parent[n]=cur.h; pq.push({n, tentative});
      }
    }
  }
  return {{},0,false};
}

} // namespace hypergrid
