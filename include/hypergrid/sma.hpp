// SPDX-License-Identifier: Apache-2.0
#pragma once
#include "hex.hpp"
#include <vector>
#include <unordered_map>
#include <algorithm>

namespace hypergrid {

struct SMAStats { size_t expansions=0; size_t prunes=0; };

inline std::pair<PathResult,SMAStats> sma_star(const Grid& g, Hex start, Hex goal, size_t mem_limit){
  SMAStats st{};
  PathResult out{{},0,false};
  if (!g.contains(start) || !g.contains(goal) || g.at(start).blocked || g.at(goal).blocked) return {out, st};
  if (mem_limit < 4) mem_limit = 4;

  struct Rec {
    Hex h; int g; int f; Hex parent; int hval;
  };
  auto hfun=[&](Hex x){ return hex_distance(x, goal); };

  std::vector<Rec> open;
  auto push=[&](Rec r){
    open.push_back(r);
    std::push_heap(open.begin(), open.end(), [](const Rec& a, const Rec& b){
      if (a.f != b.f) return a.f < b.f; // max-heap comparator (reverse) for pop_heap
      if (a.g != b.g) return a.g < b.g;
      if (a.h.q != b.h.q) return a.h.q < b.h.q;
      return a.h.r < b.h.r;
    });
  };
  auto pop_best=[&](){
    std::pop_heap(open.begin(), open.end(), [](const Rec& a, const Rec& b){
      if (a.f != b.f) return a.f < b.f;
      if (a.g != b.g) return a.g < b.g;
      if (a.h.q != b.h.q) return a.h.q < b.h.q;
      return a.h.r < b.h.r;
    });
    Rec r = open.back(); open.pop_back(); // r has worst according to comparator; we used max-heap -> need min; work around:
    // We'll instead sort and take front as best when needed to keep implementation simple and robust.
    return r;
  };

  // We'll manage open as a simple vector and pick best by sort each loop (small mem_limit keeps it cheap)
  std::unordered_map<Hex,int,HexHasher,HexEq> gbest; gbest.reserve(mem_limit*2);
  std::unordered_map<Hex,Hex,HexHasher,HexEq> parent;

  auto push_simple=[&](Rec r){
    open.push_back(r);
    if (open.size() > mem_limit){
      // prune worst (highest f, then highest g)
      auto it = std::max_element(open.begin(), open.end(), [](const Rec& a, const Rec& b){
        if (a.f != b.f) return a.f < b.f;
        if (a.g != b.g) return a.g < b.g;
        if (a.h.q != b.h.q) return a.h.q < b.h.q;
        return a.h.r < b.h.r;
      });
      open.erase(it); st.prunes++;
    }
  };

  parent[start]=start;
  push_simple(Rec{start,0,hfun(start),start,hfun(start)});
  gbest[start]=0;

  while(!open.empty()){
    std::sort(open.begin(), open.end(), [](const Rec& a, const Rec& b){
      if (a.f != b.f) return a.f < b.f;
      if (a.g != b.g) return a.g > b.g; // prefer deeper when equal f
      if (a.h.q != b.h.q) return a.h.q < b.h.q;
      return a.h.r < b.h.r;
    });
    Rec cur = open.front();
    open.erase(open.begin());
    ++st.expansions;

    if (cur.h == goal){
      std::vector<Hex> path; Hex p=goal; int cost=cur.g;
      while (!(p==parent[p])){ path.push_back(p); p = parent[p]; }
      path.push_back(start); std::reverse(path.begin(), path.end());
      return {PathResult{path,cost,true}, st};
    }

    for (auto n: neighbors(cur.h)){
      if (!g.contains(n) || g.at(n).blocked) continue;
      int ng = cur.g + g.at(n).terrain_cost;
      auto it = gbest.find(n);
      if (it==gbest.end() || ng < it->second){
        gbest[n]=ng; parent[n]=cur.h;
        int hv = hfun(n); int f = ng + hv;
        push_simple(Rec{n, ng, f, cur.h, hv});
      }
    }
  }
  return {out, st};
}

} // namespace hypergrid
