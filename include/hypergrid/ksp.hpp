// SPDX-License-Identifier: Apache-2.0
#pragma once
#include "hex.hpp"
#include "astar_filter.hpp"
#include <set>
#include <queue>

namespace hypergrid {

struct PathWithCost { std::vector<Hex> path; int cost=0; };
inline bool operator<(const PathWithCost& a, const PathWithCost& b){
  if (a.cost != b.cost) return a.cost < b.cost;
  return a.path.size() < b.path.size();
}

inline int path_cost(const Grid& g, const std::vector<Hex>& p){
  if (p.empty()) return 0;
  int c=0;
  for (size_t i=1;i<p.size();++i) c += g.at(p[i]).terrain_cost;
  return c;
}

inline std::vector<PathWithCost> k_shortest_paths(const Grid& g, Hex start, Hex goal, int K){
  std::vector<PathWithCost> A; // accepted shortest paths
  if (K<=0) return A;
  auto h = [&](Hex x){ return hex_distance(x, goal); };
  auto allow_all = [&](Hex,Hex){ return true; };
  auto base = astar_with_filter(g, start, goal, allow_all, h, 1.0, 0).first;
  if (!base.found) return A;
  A.push_back({base.path, base.cost});
  if (K==1) return A;

  struct Cand { std::vector<Hex> path; int cost; size_t spur_idx; };
  auto cmp = [](const Cand& a, const Cand& b){ return a.cost > b.cost; };
  std::priority_queue<Cand, std::vector<Cand>, decltype(cmp)> B(cmp);

  // Candidate generation loop (simplified Yen)
  for (int k=1; k<K; ++k){
    const auto& prev = A.back().path;
    std::set<std::vector<Hex>> seen; // avoid duplicates
    for (size_t i=0; i+1<prev.size(); ++i){
      // Root path: prev[0..i]
      std::vector<Hex> root(prev.begin(), prev.begin()+i+1);
      // Forbid the next edge of previous path at this spur point
      Hex spur = prev[i]; Hex banned_next = prev[i+1];
      auto allow_edge = [&](Hex u, Hex v){
        // Forbid traversing the edge spur->banned_next
        if (u.q==spur.q && u.r==spur.r && v.q==banned_next.q && v.r==banned_next.r) return false;
        // Also forbid visiting the root path nodes except spur to prevent identical prefixes
        for (size_t t=0;t<root.size()-1;++t){ if (v.q==root[t].q && v.r==root[t].r) return false; }
        return true;
      };
      auto res = astar_with_filter(g, spur, goal, allow_edge, h, 1.0, 0).first;
      if (!res.found) continue;
      // Combine
      std::vector<Hex> full = root;
      full.insert(full.end(), res.path.begin()+1, res.path.end());
      if (seen.insert(full).second){
        int c = path_cost(g, full);
        B.push({std::move(full), c, i});
      }
    }
    if (B.empty()) break;
    auto best = B.top(); B.pop();
    A.push_back({best.path, best.cost});
  }
  return A;
}

} // namespace hypergrid
