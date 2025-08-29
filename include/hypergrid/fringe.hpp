// SPDX-License-Identifier: Apache-2.0
#pragma once
#include "hex.hpp"
#include <unordered_map>
#include <vector>
#include <limits>

namespace hypergrid {

struct FringeStats { size_t expansions=0; int iters=0; };

inline std::pair<PathResult,FringeStats> fringe_search(const Grid& g, Hex s, Hex t){
  FringeStats st{};
  PathResult out{{},0,false};
  if (!g.contains(s) || !g.contains(t) || g.at(s).blocked || g.at(t).blocked) return {out, st};

  auto h = [&](Hex x){ return hex_distance(x,t); };

  struct Rec {
    Hex h; int g; Hex parent;
    int f(int w=1) const { return g + w; } // not used; h passed externally
  };

  // initial bound
  int fbound = h(s);
  std::vector<Rec> fringe;
  fringe.push_back({s,0,s});

  std::unordered_map<Hex,int,HexHasher,HexEq> best_g; best_g[s]=0;
  std::unordered_map<Hex,Hex,HexHasher,HexEq> parent; parent[s]=s;

  while(true){
    st.iters++;
    int next_bound = std::numeric_limits<int>::max()/4;
    std::vector<Rec> new_fringe;
    for (auto &rec : fringe){
      ++st.expansions;
      int f = rec.g + h(rec.h);
      if (f > fbound){ if (f < next_bound) next_bound = f; continue; }
      if (rec.h == t){
        // reconstruct
        std::vector<Hex> path; Hex p=t; int cost=rec.g;
        while (!(p==parent[p])){ path.push_back(p); p=parent[p]; }
        path.push_back(s); std::reverse(path.begin(), path.end());
        out = {path, cost, true};
        return {out, st};
      }
      for (auto n : neighbors(rec.h)){
        if (!g.contains(n) || g.at(n).blocked) continue;
        int ng = rec.g + g.at(n).terrain_cost;
        auto it = best_g.find(n);
        if (it==best_g.end() || ng < it->second){
          best_g[n]=ng; parent[n]=rec.h;
          int nf = ng + h(n);
          if (nf <= fbound){
            new_fringe.push_back({n, ng, rec.h});
          } else {
            if (nf < next_bound) next_bound = nf;
          }
        }
      }
    }
    if (new_fringe.empty()){
      if (next_bound == std::numeric_limits<int>::max()/4) return {out, st};
      fbound = next_bound;
    }
    fringe.swap(new_fringe);
  }
}

} // namespace hypergrid
