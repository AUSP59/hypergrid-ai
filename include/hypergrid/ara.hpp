// SPDX-License-Identifier: Apache-2.0
#pragma once
#include "hex.hpp"
#include <queue>
#include <unordered_map>
#include <functional>

namespace hypergrid {

struct ARAResult { PathResult best; int iterations=0; };

inline ARAResult ara_star(const Grid& g, Hex s, Hex t, double eps_start, double eps_final){
  ARAResult R; R.iterations=0; R.best={};
  if (!g.contains(s) || !g.contains(t) || g.at(s).blocked || g.at(t).blocked) return R;
  double eps = eps_start;
  std::unordered_map<Hex,int,HexHasher,HexEq> gscore;
  std::unordered_map<Hex,Hex,HexHasher,HexEq> parent;

  while (eps >= eps_final){
    struct Node{ Hex h; int g; int f; };
    auto cmp = [](const Node& a, const Node& b){ return a.f > b.f; };
    std::priority_queue<Node, std::vector<Node>, decltype(cmp)> open(cmp);
    if (R.best.found){
      // reuse previous gscore as inadmissible bound; otherwise start fresh
    } else {
      gscore.clear(); parent.clear();
    }
    gscore[s]=0; open.push({s,0,int(eps*hex_distance(s,t))});
    while(!open.empty()){
      Node cur=open.top(); open.pop();
      if (cur.h==t){
        // build path
        std::vector<Hex> path; Hex p=t; int cost=gscore[t];
        while(!(p==s)){ path.push_back(p); p=parent[p]; }
        path.push_back(s); std::reverse(path.begin(), path.end());
        if (!R.best.found || cost < R.best.cost){ R.best={path,cost,true}; }
        break;
      }
      for (auto n: neighbors(cur.h)){
        if (!g.contains(n) || g.at(n).blocked) continue;
        int ng = gscore[cur.h] + g.at(n).terrain_cost;
        auto it=gscore.find(n);
        if (it==gscore.end() || ng < it->second){
          gscore[n]=ng; parent[n]=cur.h;
          open.push({n, ng, ng + int(eps*hex_distance(n,t))});
        }
      }
    }
    R.iterations++;
    if (!R.best.found) break;
    eps = std::max(eps_final, eps*0.7); // geometric cooling
  }
  return R;
}

} // namespace hypergrid
