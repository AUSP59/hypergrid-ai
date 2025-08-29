// SPDX-License-Identifier: Apache-2.0
#pragma once
#include "hex.hpp"
#include "bloom.hpp"
#include <queue>
#include <unordered_map>

namespace hypergrid {

struct BloomStats { size_t pops=0, pushes=0, bloom_hits=0; };

inline std::pair<PathResult,BloomStats>
astar_bloom(const Grid& g, Hex s, Hex t, double weight, size_t m_bits, size_t k_hash){
  BloomStats st{};
  if (!g.contains(s) || !g.contains(t) || g.at(s).blocked || g.at(t).blocked) return {{}, st};
  struct Node { Hex h; int g; int f; };
  auto cmp = [](const Node& a, const Node& b){ return a.f > b.f; };
  std::priority_queue<Node, std::vector<Node>, decltype(cmp)> open(cmp);
  std::unordered_map<Hex,int,HexHasher,HexEq> gscore;
  std::unordered_map<Hex,Hex,HexHasher,HexEq> parent;
  Bloom bloom(m_bits, k_hash);
  auto key=[&](Hex h){ return (uint64_t(uint32_t(h.q))<<32) ^ uint64_t(uint32_t(h.r)); };

  gscore[s]=0; open.push({s,0,int(weight*hex_distance(s,t))}); st.pushes++;
  while(!open.empty()){
    Node cur=open.top(); open.pop(); st.pops++;
    if (cur.h==t){
      std::vector<Hex> path; Hex p=t; int cost=gscore[t];
      while(!(p==s)){ path.push_back(p); p=parent[p]; }
      path.push_back(s); std::reverse(path.begin(), path.end());
      return {{path, cost, true}, st};
    }
    // mark as closed in Bloom filter
    bloom.add(key(cur.h));
    for (auto n: neighbors(cur.h)){
      if (!g.contains(n) || g.at(n).blocked) continue;
      if (bloom.test(key(n))) { st.bloom_hits++; continue; } // may skip valid states
      int ng = gscore[cur.h] + g.at(n).terrain_cost;
      auto it = gscore.find(n);
      if (it==gscore.end() || ng < it->second){
        gscore[n]=ng; parent[n]=cur.h;
        open.push({n, ng, ng + int(weight*hex_distance(n,t))}); st.pushes++;
      }
    }
  }
  return {{}, st};
}

} // namespace hypergrid
