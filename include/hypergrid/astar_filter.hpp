// SPDX-License-Identifier: Apache-2.0
#pragma once
#include "hex.hpp"
#include <queue>
#include <unordered_map>
#include <functional>
#include <chrono>

namespace hypergrid {

struct SearchStats { size_t pops=0; size_t pushes=0; long microseconds=0; size_t mem_bytes=0; };

inline std::pair<PathResult, SearchStats>
astar_with_filter(const Grid& g, Hex start, Hex goal,
                  std::function<bool(Hex,Hex)> allow_edge,
                  std::function<int(Hex)> hfun,
                  double weight=1.0, size_t max_expansions=0){
  using clock = std::chrono::steady_clock;
  auto t0 = clock::now();
  SearchStats st{};
  if (!g.contains(start) || !g.contains(goal)) return {{}, st};
  if (g.at(start).blocked || g.at(goal).blocked) return {{}, st};
  struct Node { Hex h; int g; int f; };
  auto cmp = [](const Node& a, const Node& b){ return a.f > b.f; };
  std::priority_queue<Node, std::vector<Node>, decltype(cmp)> open(cmp);
  std::unordered_map<Hex,int,HexHasher,HexEq> gscore;
  std::unordered_map<Hex,Hex,HexHasher,HexEq> parent;
  gscore[start]=0; open.push({start,0,int(weight*hfun(start))}); st.pushes++;
  while(!open.empty()){
    if (max_expansions && st.pops>=max_expansions) break;
    Node cur = open.top(); open.pop(); st.pops++;
    if (cur.h == goal){
      std::vector<Hex> path; Hex p=goal; int cost=gscore[goal];
      while(!(p==start)){ path.push_back(p); p=parent[p]; }
      path.push_back(start); std::reverse(path.begin(), path.end());
      st.mem_bytes = (gscore.size()*(sizeof(Hex)+sizeof(int)) + parent.size()*(sizeof(Hex)+sizeof(Hex)));
      st.microseconds = std::chrono::duration_cast<std::chrono::microseconds>(clock::now()-t0).count();
      return {{path, cost, true}, st};
    }
    for (auto n : neighbors(cur.h)){
      if (!g.contains(n) || g.at(n).blocked) continue;
      if (allow_edge && !allow_edge(cur.h, n)) continue;
      int ng = gscore[cur.h] + g.at(n).terrain_cost;
      auto it = gscore.find(n);
      if (it==gscore.end() || ng < it->second){
        gscore[n]=ng; parent[n]=cur.h;
        int hf = int(weight * hfun(n));
        open.push({n, ng, ng + hf}); st.pushes++;
      }
    }
  }
  st.mem_bytes = (gscore.size()*(sizeof(Hex)+sizeof(int)) + parent.size()*(sizeof(Hex)+sizeof(Hex)));
  st.microseconds = std::chrono::duration_cast<std::chrono::microseconds>(clock::now()-t0).count();
  return {{}, st};
}

} // namespace hypergrid
