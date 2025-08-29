\
// SPDX-License-Identifier: Apache-2.0
#pragma once
#include "hex.hpp"
#include <vector>
#include <unordered_set>
#include <string>
#include <sstream>

namespace hypergrid {

struct VerifyMultiReport {
  bool ok=false;
  std::string reason;
  int agents=0;
  int makespan=0;
};

struct StepIn { int q; int r; int t; };
struct AgentSteps { std::vector<StepIn> steps; };

inline bool neighbor_or_same(Hex a, Hex b){
  if (a.q==b.q && a.r==b.r) return true;
  for (auto n: neighbors(a)) if (n.q==b.q && n.r==b.r) return true;
  return false;
}

inline VerifyMultiReport verify_multi(const Grid& g, const std::vector<AgentSteps>& P, bool check_edge_swaps=true){
  VerifyMultiReport R; R.ok=false; R.agents=(int)P.size(); R.makespan=0;
  // Build occupancy map: (q,r,t) -> agent index count
  struct Key { int q; int r; int t; };
  struct KeyHash { size_t operator()(Key const& k) const noexcept { return std::hash<long long>{}(((long long)k.q<<40)^((long long)k.r<<20)^(long long)k.t); } };
  struct KeyEq { bool operator()(Key const& a, Key const& b) const noexcept { return a.q==b.q && a.r==b.r && a.t==b.t; } };
  std::unordered_set<long long> edges; // encode (uq,ur,vq,vr,t)
  auto edge_key=[&](int uq,int ur,int vq,int vr,int t)->long long{
    long long v = ((long long)uq<<48)^((long long)ur<<32)^((long long)vq<<16)^(long long)vr;
    return (v<<5) ^ (long long)t;
  };
  auto vk=[&](int q,int r,int t)->long long{ return ((long long)q<<40)^((long long)r<<20)^(long long)t; };

  // Check basic validity
  for (size_t i=0;i<P.size();++i){
    auto &S = P[i].steps;
    for (size_t k=0;k<S.size();++k){
      Hex h{S[k].q,S[k].r};
      if (!g.contains(h)) { R.reason="step out of grid"; return R; }
      if (g.at(h).blocked){ R.reason="step on obstacle"; return R; }
      if (k>0){
        Hex prev{S[k-1].q,S[k-1].r};
        int dt = S[k].t - S[k-1].t;
        if (dt<=0){ R.reason="non-increasing time"; return R; }
        if (!neighbor_or_same(prev,h)){ R.reason="non-adjacent move"; return R; }
      }
      if (S[k].t>R.makespan) R.makespan=S[k].t;
    }
  }
  // Vertex conflicts
  std::unordered_set<long long> occ;
  for (size_t i=0;i<P.size();++i){
    for (auto s: P[i].steps){
      long long k = vk(s.q,s.r,s.t);
      if (!occ.insert(k).second){ R.reason="vertex conflict"; return R; }
    }
  }
  // Edge conflicts
  if (check_edge_swaps){
    for (size_t i=0;i<P.size();++i){
      auto &S = P[i].steps;
      for (size_t k=1;k<S.size();++k){
        auto u = S[k-1], v=S[k];
        long long fwd = edge_key(u.q,u.r,v.q,v.r,v.t);
        long long rev = edge_key(v.q,v.r,u.q,u.r,v.t);
        if (edges.count(rev)) { R.reason="edge swap conflict"; return R; }
        edges.insert(fwd);
      }
    }
  }
  R.ok=true; R.reason="ok"; return R;
}

} // namespace hypergrid
