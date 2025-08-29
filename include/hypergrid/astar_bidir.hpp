// SPDX-License-Identifier: Apache-2.0
#pragma once
#include "hex.hpp"
#include <queue>
#include <unordered_map>

namespace hypergrid {

struct BidirResult {
  std::vector<Hex> path;
  int cost = 0;
  bool found = false;
};

struct NodeKey { Hex h; bool from_start; };
struct HexHasher { size_t operator()(const Hex& h) const noexcept { return (size_t(h.q)<<32) ^ size_t(h.r); } };
struct HexEq { bool operator()(const Hex& a, const Hex& b) const noexcept { return a.q==b.q && a.r==b.r; } };

inline BidirResult astar_bidir(const Grid& g, Hex start, Hex goal) {
  if (!g.contains(start) || !g.contains(goal)) return {{},0,false};
  if (g.at(start).blocked || g.at(goal).blocked) return {{},0,false};
  auto hfun = [&](Hex x, Hex y){ return hex_distance(x, y); };

  struct Node { Hex h; int g; int f; bool dir; };
  auto cmp = [](const Node& a, const Node& b){ return a.f > b.f; };
  std::priority_queue<Node, std::vector<Node>, decltype(cmp)> open(cmp);

  std::unordered_map<Hex, int, HexHasher, HexEq> gS, gT;
  std::unordered_map<Hex, Hex, HexHasher, HexEq> pS, pT;

  gS[start]=0; gT[goal]=0;
  open.push({start,0,hfun(start,goal),true});
  open.push({goal,0,hfun(goal,start),false});

  int best = std::numeric_limits<int>::max();
  Hex meetS = start, meetT = goal;
  bool met=false;

  while(!open.empty()){
    Node cur = open.top(); open.pop();
    if (cur.dir){ // expand from start
      if (gS[cur.h] + hfun(cur.h, goal) >= best) continue;
      for (auto n : neighbors(cur.h)){
        if (!g.contains(n) || g.at(n).blocked) continue;
        long cand = long(gS[cur.h]) + g.at(n).terrain_cost;
        if (cand < 0 || cand > std::numeric_limits<int>::max()) continue;
        int tentative = int(cand);
        if (!gS.count(n) || tentative < gS[n]){
          gS[n]=tentative; pS[n]=cur.h;
          open.push({n, tentative, tentative + hfun(n, goal), true});
          if (gT.count(n)){
            int total = tentative + gT[n];
            if (total < best){ best = total; meetS = n; meetT = n; met=true; }
          }
        }
      }
    } else { // expand from goal
      if (gT[cur.h] + hfun(cur.h, start) >= best) continue;
      for (auto n : neighbors(cur.h)){
        if (!g.contains(n) || g.at(n).blocked) continue;
        long cand = long(gT[cur.h]) + g.at(n).terrain_cost;
        if (cand < 0 || cand > std::numeric_limits<int>::max()) continue;
        int tentative = int(cand);
        if (!gT.count(n) || tentative < gT[n]){
          gT[n]=tentative; pT[n]=cur.h;
          open.push({n, tentative, tentative + hfun(n, start), false});
          if (gS.count(n)){
            int total = tentative + gS[n];
            if (total < best){ best = total; meetS = n; meetT = n; met=true; }
          }
        }
      }
    }
  }

  if (!met) return {{},0,false};

  // reconstruct path from start->meet and meet->goal
  std::vector<Hex> left, right;
  Hex x = meetS; while (!(x==start)) { left.push_back(x); x = pS[x]; }
  left.push_back(start);
  std::reverse(left.begin(), left.end());

  Hex y = meetT; while (!(y==goal)) { right.push_back(pT[y]); y = pT[y]; }
  // right currently from meet->goal inclusive; ensure overlap handled
  std::vector<Hex> path = left;
  for (size_t i=1;i<right.size();++i) path.push_back(right[i]);

  return {path, best, true};
}

} // namespace hypergrid
