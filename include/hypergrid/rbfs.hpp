// SPDX-License-Identifier: Apache-2.0
#pragma once
#include "hex.hpp"
#include <limits>
#include <vector>
#include <unordered_map>

namespace hypergrid {

struct RBFSResult { PathResult res; size_t expansions=0; };

inline int hdist(Hex a, Hex b){ return hex_distance(a,b); }

namespace detail {
inline int rbfs(const Grid& g, Hex cur, Hex goal, int gcost, int flimit,
                std::unordered_map<Hex,Hex,HexHasher,HexEq>& parent,
                std::unordered_map<Hex,int,HexHasher,HexEq>& gbest,
                size_t& expansions, PathResult& out){
  ++expansions;
  int fcur = gcost + hdist(cur, goal);
  if (fcur > flimit) return fcur;
  if (cur == goal){
    out.found=true; out.cost=gcost;
    std::vector<Hex> path; Hex p=goal; while(!(p==parent[p])){ path.push_back(p); p=parent[p]; }
    path.push_back(p); std::reverse(path.begin(), path.end()); out.path=std::move(path);
    return -1;
  }
  // Generate successors
  struct Child { Hex h; int g; int f; };
  std::vector<Child> succs; succs.reserve(6);
  for (auto n : neighbors(cur)){
    if (!g.contains(n) || g.at(n).blocked) continue;
    int ng = gcost + g.at(n).terrain_cost;
    auto it = gbest.find(n);
    if (it!=gbest.end() && ng >= it->second) continue;
    gbest[n]=ng; parent[n]=cur;
    succs.push_back(Child{n, ng, ng + hdist(n, goal)});
  }
  if (succs.empty()) return std::numeric_limits<int>::max()/4;
  // Loop best-first with alternative bound
  while(true){
    std::sort(succs.begin(), succs.end(), [](const Child& a, const Child& b){ return a.f < b.f; });
    Child best = succs[0];
    if (best.f > flimit) return best.f;
    int alt = succs.size()>1 ? succs[1].f : std::numeric_limits<int>::max()/4;
    PathResult tmp; tmp.found=false;
    int t = rbfs(g, best.h, goal, best.g, std::min(flimit, alt), parent, gbest, expansions, tmp);
    if (t == -1){ out = tmp; return -1; }
    // elevate best's f to returned bound
    succs[0].f = t;
  }
}
} // namespace detail

inline RBFSResult rbfs_search(const Grid& g, Hex s, Hex t){
  RBFSResult R{}; R.res.found=false; R.res.cost=0; R.expansions=0;
  if (!g.contains(s) || !g.contains(t) || g.at(s).blocked || g.at(t).blocked) return R;
  std::unordered_map<Hex,Hex,HexHasher,HexEq> parent; parent[s]=s;
  std::unordered_map<Hex,int,HexHasher,HexEq> gbest; gbest[s]=0;
  PathResult out; out.found=false;
  int f0 = hdist(s,t);
  int r = detail::rbfs(g, s, t, 0, std::numeric_limits<int>::max()/4, parent, gbest, R.expansions, out);
  if (r==-1) R.res = out;
  return R;
}

} // namespace hypergrid
