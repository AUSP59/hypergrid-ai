\
// SPDX-License-Identifier: Apache-2.0
#pragma once
#include "hex.hpp"
#include <queue>
#include <unordered_map>
#include <array>

namespace hypergrid {

inline PathResult hpa_search(const Grid& g, Hex start, Hex goal, int stride){
  if (stride < 1) stride = 1;
  PathResult out{{},0,false};
  if (!g.contains(start) || !g.contains(goal) || g.at(start).blocked || g.at(goal).blocked) return out;
  struct Node { Hex h; int g; int f; };
  auto cmp = [](const Node& a, const Node& b){ return a.f>b.f || (a.f==b.f && a.g>b.g); };
  std::priority_queue<Node,std::vector<Node>,decltype(cmp)> open(cmp);
  std::unordered_map<Hex,int,HexHasher,HexEq> gbest;
  std::unordered_map<Hex,Hex,HexHasher,HexEq> parent;
  auto hfun=[&](Hex x){ return hex_distance(x, goal); };
  const std::array<Hex,6> dirs = { Hex{1,0}, Hex{1,-1}, Hex{0,-1}, Hex{-1,0}, Hex{-1,1}, Hex{0,1} };
  auto try_relax=[&](Hex to, Hex from, int ng){
    auto it = gbest.find(to);
    if (it==gbest.end() || ng < it->second){
      gbest[to]=ng; parent[to]=from;
      open.push(Node{to, ng, ng + hfun(to)});
    }
  };
  gbest[start]=0; parent[start]=start; open.push(Node{start,0,hfun(start)});
  while(!open.empty()){
    Node cur = open.top(); open.pop();
    if (cur.h == goal){
      std::vector<Hex> path; Hex p=goal; int cost=cur.g;
      while (!(p==parent[p])){ path.push_back(p); p = parent[p]; }
      path.push_back(start); std::reverse(path.begin(), path.end());
      return PathResult{path,cost,true};
    }
    // 1-step neighbors
    for (auto n: neighbors(cur.h)){
      if (!g.contains(n) || g.at(n).blocked) continue;
      int ng = cur.g + g.at(n).terrain_cost;
      try_relax(n, cur.h, ng);
    }
    // coarse steps
    for (auto d : dirs){
      Hex n = cur.h;
      int acc = 0;
      for (int s=0; s<stride; ++s){
        n = Hex{ n.q + d.q, n.r + d.r };
        if (!g.contains(n) || g.at(n).blocked) break;
        acc += g.at(n).terrain_cost;
        try_relax(n, cur.h, cur.g + acc);
      }
    }
  }
  return out;
}

} // namespace hypergrid
