// SPDX-License-Identifier: Apache-2.0
#pragma once
#include "hex.hpp"
#include <queue>
#include <unordered_map>
#include <limits>
#include <functional>

namespace hypergrid {

struct LPAKey { int k1; int k2; };
inline bool operator<(const LPAKey& a, const LPAKey& b){ return (a.k1<b.k1) || (a.k1==b.k1 && a.k2<b.k2); }

struct LPAStar {
  const Grid& g;
  Hex start, goal;
  std::unordered_map<Hex,int,HexHasher,HexEq> gval;
  std::unordered_map<Hex,int,HexHasher,HexEq> rhs;
  std::unordered_map<Hex,LPAKey,HexHasher,HexEq> keymap;
  std::priority_queue<std::pair<LPAKey,Hex>,
                      std::vector<std::pair<LPAKey,Hex>>,
                      std::function<bool(const std::pair<LPAKey,Hex>&, const std::pair<LPAKey,Hex>&)>> U;
  LPAStar(const Grid& grid, Hex s, Hex t)
  : g(grid), start(s), goal(t),
    U([&](auto const& a, auto const& b){
      if (a.first.k1!=b.first.k1) return a.first.k1 > b.first.k1;
      return a.first.k2 > b.first.k2;
    })
  {
    gval.reserve(1024); rhs.reserve(1024); keymap.reserve(1024);
    rhs[start]=0; gval[start]=std::numeric_limits<int>::max()/4;
    LPAKey k = calculateKey(start);
    U.push({k, start}); keymap[start]=k;
  }
  int heuristic(Hex a, Hex b) const { return hex_distance(a,b); }
  LPAKey calculateKey(Hex u) const {
    int gv = (gval.count(u)? gval.at(u) : std::numeric_limits<int>::max()/4);
    int rv = (rhs.count(u)? rhs.at(u) : std::numeric_limits<int>::max()/4);
    int m = (gv<rv? gv:rv);
    return LPAKey{ m + heuristic(u,goal), m };
  }
  void UpdateVertex(Hex u){
    if (!(u==start)){
      int best = std::numeric_limits<int>::max()/4;
      for (auto s : neighbors(u)){
        if (!g.contains(s) || g.at(s).blocked) continue;
        int gs = (gval.count(s)? gval[s] : std::numeric_limits<int>::max()/4);
        long cand = long(gs) + g.at(u).terrain_cost; // edge s->u
        if (cand < best) best = (int)cand;
      }
      if (best==std::numeric_limits<int>::max()/4) rhs.erase(u); else rhs[u]=best;
    }
    int gv = (gval.count(u)? gval[u] : std::numeric_limits<int>::max()/4);
    int rv = (rhs.count(u)? rhs[u] : std::numeric_limits<int>::max()/4);
    if (gv != rv){
      LPAKey k = calculateKey(u);
      U.push({k,u});
      keymap[u]=k;
    }
  }
  void compute_shortest_path(){
    while(true){
      if (U.empty()) break;
      auto top = U.top(); U.pop();
      Hex u = top.second; LPAKey k_old = top.first;
      auto it = keymap.find(u);
      if (it!=keymap.end() && (k_old.k1!=it->second.k1 || k_old.k2!=it->second.k2)) continue;
      LPAKey k_new = calculateKey(u);
      int gv = (gval.count(u)? gval[u] : std::numeric_limits<int>::max()/4);
      int rv = (rhs.count(u)? rhs[u] : std::numeric_limits<int>::max()/4);
      if (k_old < k_new){ U.push({k_new,u}); keymap[u]=k_new; continue; }
      if (gv > rv){
        gval[u]=rv;
        for (auto n: neighbors(u)){
          if (!g.contains(n) || g.at(n).blocked) continue;
          UpdateVertex(n);
        }
      } else {
        gval[u]=std::numeric_limits<int>::max()/4;
        UpdateVertex(u);
        for (auto n: neighbors(u)){
          if (!g.contains(n) || g.at(n).blocked) continue;
          UpdateVertex(n);
        }
      }
      int gg = (gval.count(goal)? gval[goal] : std::numeric_limits<int>::max()/4);
      int rg = (rhs.count(goal)? rhs[goal] : std::numeric_limits<int>::max()/4);
      if (gg==rg) break;
    }
  }
  PathResult extract_path(){
    PathResult out; out.found=false; out.cost=0;
    int gg = (gval.count(goal)? gval[goal] : std::numeric_limits<int>::max()/4);
    int rg = (rhs.count(goal)? rhs[goal] : std::numeric_limits<int>::max()/4);
    if (gg==std::numeric_limits<int>::max()/4 || rg==std::numeric_limits<int>::max()/4) return out;
    std::vector<Hex> path; path.push_back(goal);
    Hex cur = goal; int guard= (2*g.radius+1)*(2*g.radius+1)+10;
    while (!(cur==start) && guard-- > 0){
      int best = std::numeric_limits<int>::max()/4; Hex bestp{0,0}; bool ok=false;
      for (auto p : neighbors(cur)){
        if (!g.contains(p) || g.at(p).blocked) continue;
        int gp = (gval.count(p)? gval[p] : std::numeric_limits<int>::max()/4);
        long cand = long(gp) + g.at(cur).terrain_cost; // p->cur
        if (cand < best){ best=(int)cand; bestp=p; ok=true; }
      }
      if (!ok) return out;
      path.push_back(bestp);
      cur = bestp;
    }
    std::reverse(path.begin(), path.end());
    out.found=true; out.cost=gval[goal]; out.path=std::move(path);
    return out;
  }
  void apply_update(Hex h, bool blocked, int terrain_cost){
    (void)blocked; (void)terrain_cost;
    UpdateVertex(h);
    for (auto n: neighbors(h)) if (g.contains(n) && !g.at(n).blocked) UpdateVertex(n);
  }
};

} // namespace hypergrid
