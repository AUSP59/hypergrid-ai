// SPDX-License-Identifier: Apache-2.0
#pragma once
#include "hex.hpp"
#include "dijkstra.hpp"
#include <unordered_map>
#include <vector>
#include <limits>

namespace hypergrid {

struct LandmarkDistances {
  Hex L;
  std::unordered_map<Hex, int, HexHasher, HexEq> dist; // d(L, x)
};

struct LandmarkSet {
  std::vector<LandmarkDistances> data;
  int k() const noexcept { return (int)data.size(); }
  [[nodiscard]] int h(Hex x, Hex t) const {
    // ALT heuristic: max |d(L,t) - d(L,x)| over landmarks L
    int best = 0;
    for (auto const& ld : data){
      auto itx = ld.dist.find(x);
      auto itt = ld.dist.find(t);
      if (itx==ld.dist.end() || itt==ld.dist.end()) continue;
      int v = std::abs(itt->second - itx->second);
      if (v > best) best = v;
    }
    return best;
  }
};

inline std::vector<Hex> canonical_corners(int R){
  // 6 axial corners of a radius-R hex
  return { Hex{ R, -R}, Hex{ 0, -R}, Hex{-R, 0},
           Hex{-R,  R}, Hex{ 0,  R}, Hex{ R, 0} };
}

inline LandmarkSet build_landmarks(const Grid& g, int k){
  LandmarkSet S;
  if (k <= 0) return S;
  auto corners = canonical_corners(g.radius);
  // Filter corners that exist (blocked allowed; we still compute distances around them)
  std::vector<Hex> seeds;
  for (auto c : corners) if (g.contains(c)) seeds.push_back(c);
  if (seeds.empty()) seeds.push_back(Hex{g.radius, -g.radius});
  // If k > seeds, sprinkle along edges
  while ((int)seeds.size() < k){
    int q = (int)seeds.size() % (2*g.radius+1) - g.radius;
    seeds.push_back(Hex{q, -g.radius});
  }
  seeds.resize(k);

  for (auto L : seeds){
    // Run Dijkstra from L to get true SP distances (admissible & consistent via triangle inequality)
    std::unordered_map<Hex,int,HexHasher,HexEq> dist;
    // Reuse dijkstra() by swapping roles: run from L to all by relaxing until queue empty.
    // We'll implement a local SSSP for performance (duplicated minimal code).
    struct Node { Hex h; int g; };
    auto cmp = [](const Node& a, const Node& b){ return a.g > b.g; };
    std::priority_queue<Node, std::vector<Node>, decltype(cmp)> pq(cmp);
    if (!g.contains(L) || g.at(L).blocked) continue;
    dist[L]=0; pq.push({L,0});
    while(!pq.empty()){
      Node cur = pq.top(); pq.pop();
      for (auto n : neighbors(cur.h)){
        if (!g.contains(n) || g.at(n).blocked) continue;
        long cand = long(dist[cur.h]) + g.at(n).terrain_cost;
        if (cand < 0 || cand > std::numeric_limits<int>::max()) continue;
        int tentative = int(cand);
        auto it = dist.find(n);
        if (it==dist.end() || tentative < it->second){
          dist[n]=tentative; pq.push({n, tentative});
        }
      }
    }
    S.data.push_back(LandmarkDistances{L, std::move(dist)});
  }
  return S;
}

} // namespace hypergrid
