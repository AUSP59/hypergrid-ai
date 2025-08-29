// SPDX-License-Identifier: Apache-2.0
#pragma once
#include "hex.hpp"
#include <queue>
#include <unordered_map>

namespace hypergrid {

inline PathResult bfs_unit_cost(const Grid& g, Hex s, Hex t){
  if (!g.contains(s) || !g.contains(t) || g.at(s).blocked || g.at(t).blocked) return {{},0,false};
  std::queue<Hex> q;
  std::unordered_map<Hex,Hex,HexHasher,HexEq> parent;
  std::unordered_map<Hex,bool,HexHasher,HexEq> seen;
  q.push(s); seen[s]=true;
  while(!q.empty()){
    Hex u = q.front(); q.pop();
    if (u==t){
      std::vector<Hex> path; Hex p = t; int cost=0;
      while(!(p==s)){ path.push_back(p); cost += g.at(p).terrain_cost; p = parent[p]; }
      path.push_back(s); std::reverse(path.begin(), path.end());
      return {path, cost, true};
    }
    for (auto v : neighbors(u)){
      if (!g.contains(v) || g.at(v).blocked) continue;
      if (g.at(v).terrain_cost != 1) continue; // BFS only valid on unit-cost
      if (!seen[v]){ seen[v]=true; parent[v]=u; q.push(v); }
    }
  }
  return {{},0,false};
}

} // namespace hypergrid
