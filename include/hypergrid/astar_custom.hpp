// SPDX-License-Identifier: Apache-2.0
#pragma once
#include "hex.hpp"
#include <queue>
#include <unordered_map>
#include <functional>

namespace hypergrid {

inline PathResult astar_custom(const Grid& g, Hex start, Hex goal,
                               std::function<int(Hex)> hfun,
                               double weight=1.0, size_t max_expansions=0){
  if (!g.contains(start) || !g.contains(goal)) return {{},0,false};
  if (g.at(start).blocked || g.at(goal).blocked) return {{},0,false};
  struct Node { Hex h; int g; int f; };
  auto cmp = [](const Node& a, const Node& b){ return a.f > b.f; };
  std::priority_queue<Node, std::vector<Node>, decltype(cmp)> open(cmp);
  std::unordered_map<Hex,int,HexHasher,HexEq> gscore;
  std::unordered_map<Hex,Hex,HexHasher,HexEq> parent;
  gscore[start]=0; open.push({start,0,int(weight*hfun(start))});
  size_t pops=0;
  while(!open.empty()){
    if (max_expansions && pops>=max_expansions) return {{},0,false};
    Node cur = open.top(); open.pop(); ++pops;
    if (cur.h == goal){
      std::vector<Hex> path; Hex p=goal; int cost=gscore[goal];
      while(!(p==start)){ path.push_back(p); p=parent[p]; }
      path.push_back(start); std::reverse(path.begin(), path.end());
      return {path, cost, true};
    }
    for (auto n : neighbors(cur.h)){
      if (!g.contains(n) || g.at(n).blocked) continue;
      long cand = long(gscore[cur.h]) + g.at(n).terrain_cost;
      if (cand < 0 || cand > std::numeric_limits<int>::max()) continue;
      int tentative = int(cand);
      auto it = gscore.find(n);
      if (it==gscore.end() || tentative < it->second){
        gscore[n]=tentative; parent[n]=cur.h;
        int hf = int(weight * hfun(n));
        open.push({n, tentative, tentative + hf});
      }
    }
  }
  return {{},0,false};
}

} // namespace hypergrid
