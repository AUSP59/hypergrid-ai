// SPDX-License-Identifier: Apache-2.0
#pragma once
#include "hex.hpp"
#include <queue>
#include <unordered_map>
#include <map>
#include <limits>
#include <functional>

namespace hypergrid {

struct Key { int k1; int k2; };
inline bool operator<(const Key& a, const Key& b){ return (a.k1<b.k1) || (a.k1==b.k1 && a.k2<b.k2); }

struct DStarLite {
  const Grid& g;
  Hex start, goal;
  std::unordered_map<Hex,int,HexHasher,HexEq> gval;
  std::unordered_map<Hex,int,HexHasher,HexEq> rhs;
  std::unordered_map<Hex,Key,HexHasher,HexEq> keymap;
  std::priority_queue<std::pair<Key,Hex>,
                      std::vector<std::pair<Key,Hex>>,
                      std::function<bool(const std::pair<Key,Hex>&, const std::pair<Key,Hex>&)>> U;
  DStarLite(const Grid& grid, Hex s, Hex t)
  : g(grid), start(s), goal(t),
    U([&](auto const& a, auto const& b){
      if (a.first.k1!=b.first.k1) return a.first.k1 > b.first.k1;
      return a.first.k2 > b.first.k2;
    })
  {
    // Initialize
    gval.reserve(1024); rhs.reserve(1024); keymap.reserve(1024);
    rhs[goal]=0; gval[goal]=std::numeric_limits<int>::max()/4;
    Key k = calculateKey(goal);
    U.push({k, goal}); keymap[goal]=k;
  }

  int heuristic(Hex a, Hex b) const { return hex_distance(a,b); }

  Key calculateKey(Hex u) const {
    auto git = gval.find(u);
    auto rit = rhs.find(u);
    int gv = (git==gval.end()? std::numeric_limits<int>::max()/4 : git->second);
    int rv = (rit==rhs.end()? std::numeric_limits<int>::max()/4 : rit->second);
    int m = (gv<rv? gv:rv);
    return Key{ m + heuristic(start,u), m };
  }

  void UpdateVertex(Hex u){
    if (!(u.q==goal.q && u.r==goal.r)){
      int best = std::numeric_limits<int>::max()/4;
      for (auto s : neighbors(u)){
        if (!g.contains(s) || g.at(s).blocked) continue;
        auto git = gval.find(s);
        int gs = (git==gval.end()? std::numeric_limits<int>::max()/4 : git->second);
        long cand = long(gs) + g.at(s).terrain_cost;
        if (cand < best) best = (int)cand;
      }
      if (best==std::numeric_limits<int>::max()/4) rhs.erase(u); else rhs[u]=best;
    }
    auto git = gval.find(u);
    int gv = (git==gval.end()? std::numeric_limits<int>::max()/4 : git->second);
    int rv = (rhs.count(u)? rhs[u] : std::numeric_limits<int>::max()/4);
    // remove from U: lazy removal by key mismatch
    if (gv != rv){
      Key k = calculateKey(u);
      U.push({k,u});
      keymap[u]=k;
    }
  }

  void compute_shortest_path(){
    while(!U.empty()){
      auto top = U.top(); U.pop();
      Hex u = top.second; Key k_old = top.first;
      Key k_new = calculateKey(u);
      auto it = keymap.find(u);
      if (it!=keymap.end() && (k_old.k1!=it->second.k1 || k_old.k2!=it->second.k2)){
        continue; // outdated
      }
      if (k_old < k_new){
        U.push({k_new,u}); keymap[u]=k_new; continue;
      }
      int gv = (gval.count(u)? gval[u] : std::numeric_limits<int>::max()/4);
      int rv = (rhs.count(u)? rhs[u] : std::numeric_limits<int>::max()/4);
      if (gv > rv){
        gval[u] = rv;
        for (auto p : neighbors(u)){
          if (!g.contains(p) || g.at(p).blocked) continue;
          UpdateVertex(p);
        }
      } else {
        gval[u] = std::numeric_limits<int>::max()/4;
        UpdateVertex(u);
        for (auto p : neighbors(u)){
          if (!g.contains(p) || g.at(p).blocked) continue;
          UpdateVertex(p);
        }
      }
      // Stop when start is consistent and no smaller key
      int gs = (gval.count(start)? gval[start] : std::numeric_limits<int>::max()/4);
      int rs = (rhs.count(start)? rhs[start] : std::numeric_limits<int>::max()/4);
      Key ks = calculateKey(start);
      if (!(ks < calculateKey(u)) && gs == rs) break;
    }
  }

  PathResult extract_path(){
    PathResult out; out.found=false; out.cost=0;
    int gs = (gval.count(start)? gval[start] : std::numeric_limits<int>::max()/4);
    int rs = (rhs.count(start)? rhs[start] : std::numeric_limits<int>::max()/4);
    if (gs==std::numeric_limits<int>::max()/4 || rs==std::numeric_limits<int>::max()/4) return out;
    // Follow greedy by best successor cost
    std::vector<Hex> path; path.push_back(start);
    Hex cur = start; int cost=0; int guard= (2*g.radius+1)*(2*g.radius+1)+10;
    while (!(cur==goal) && guard-- > 0){
      int best = std::numeric_limits<int>::max()/4; Hex bestn{0,0}; bool found=false;
      for (auto n : neighbors(cur)){
        if (!g.contains(n) || g.at(n).blocked) continue;
        int gn = (gval.count(n)? gval[n] : std::numeric_limits<int>::max()/4);
        long cand = long(gn) + g.at(n).terrain_cost;
        if (cand < best){ best=(int)cand; bestn=n; found=true; }
      }
      if (!found) return out;
      path.push_back(bestn);
      cost += g.at(bestn).terrain_cost;
      cur = bestn;
    }
    if (!(cur==goal)) return out;
    out.found=true; out.cost=cost; out.path=std::move(path);
    return out;
  }

  // Apply cell update and refresh
  void apply_update(Hex h, bool blocked, int terrain_cost){
    if (!g.contains(h)) return;
    // We cannot modify const Grid reference; caller must rebuild D* Lite if topology changes.
    // This variant assumes the Grid external object has been updated already; we only fix rhs/g around neighbors.
    for (auto p : neighbors(h)){
      if (!g.contains(p) || g.at(p).blocked) continue;
      UpdateVertex(p);
    }
    UpdateVertex(h);
  }
};

} // namespace hypergrid
