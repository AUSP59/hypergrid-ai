// SPDX-License-Identifier: Apache-2.0
#pragma once
#include "hex.hpp"
#include <vector>
#include <limits>

namespace hypergrid {

inline PathResult dials_shortest_path(const Grid& g, Hex start, Hex goal, int max_edge_cost){
  if (!g.contains(start) || !g.contains(goal)) return {{},0,false};
  if (g.at(start).blocked || g.at(goal).blocked) return {{},0,false};
  const int INF = std::numeric_limits<int>::max()/4;
  const int NQ = 2*g.radius+1;
  const int NCELLS = NQ*NQ;
  std::vector<int> dist_map(NCELLS, INF);
  std::vector<Hex> parent_map(NCELLS, Hex{0,0});
  auto idx=[&](Hex h){ return (h.q + g.radius)*NQ + (h.r + g.radius); };
  auto inb=[&](Hex h){ return g.contains(h) && !g.at(h).blocked; };
  auto at=[&](Hex h){ return g.at(h); };

  int max_dist = max_edge_cost * NCELLS;
  std::vector<std::vector<Hex>> buckets(max_dist+1);
  dist_map[idx(start)] = 0;
  buckets[0].push_back(start);
  int current = 0;
  while (current <= max_dist){
    while (current <= max_dist && buckets[current].empty()) ++current;
    if (current > max_dist) break;
    Hex u = buckets[current].back(); buckets[current].pop_back();
    int du = dist_map[idx(u)];
    if (u == goal){
      // reconstruct
      std::vector<Hex> path; Hex p=goal;
      while (!(p==start)){ path.push_back(p); p = parent_map[idx(p)]; }
      path.push_back(start); std::reverse(path.begin(), path.end());
      return {path, du, true};
    }
    for (auto n : neighbors(u)){
      if (!inb(n)) continue;
      int w = at(n).terrain_cost;
      int alt = du + w;
      int& dn = dist_map[idx(n)];
      if (alt < dn){
        dn = alt; parent_map[idx(n)] = u;
        int b = alt;
        if (b <= max_dist) buckets[b].push_back(n);
      }
    }
  }
  return {{},0,false};
}

} // namespace hypergrid
