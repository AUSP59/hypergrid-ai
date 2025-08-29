// SPDX-License-Identifier: Apache-2.0
#pragma once
#include "hex.hpp"
#include <queue>
#include <unordered_map>
#include <tuple>

namespace hypergrid {

// Directions in axial neighbors order
inline int dir_index(Hex from, Hex to){
  auto ns = neighbors(from);
  for (int i=0;i<6;i++) if (ns[i].q==to.q && ns[i].r==to.r) return i;
  return -1;
}

struct TurnResult { PathResult base; int turns=0; };

inline TurnResult astar_turn(const Grid& g, Hex start, Hex goal, int turn_penalty){
  TurnResult TR; TR.base = {{},0,false}; TR.turns=0;
  if (!g.contains(start) || !g.contains(goal) || g.at(start).blocked || g.at(goal).blocked) return TR;
  struct State { Hex h; int dir; }; // dir in [0..5], -1 none
  struct Node { State s; int g; int f; int turns; };
  auto cmp = [](const Node& a, const Node& b){ return a.f > b.f; };
  std::priority_queue<Node, std::vector<Node>, decltype(cmp)> open(cmp);

  struct KeyHash {
    size_t operator()(State const& s) const noexcept {
      return std::hash<long long>{}(((long long)s.h.q<<32) ^ (long long)s.h.r ^ (long long)(s.dir+1));
    }
  };
  struct KeyEq { bool operator()(State const& a, State const& b) const noexcept { return a.h.q==b.h.q && a.h.r==b.h.r && a.dir==b.dir; } };

  std::unordered_map<State,int,KeyHash,KeyEq> gscore;
  std::unordered_map<State,State,KeyHash,KeyEq> parent;
  State S{start, -1};
  gscore[S]=0; parent[S]=S;
  open.push(Node{S, 0, hex_distance(start, goal), 0});

  auto hfun = [&](Hex x){ return hex_distance(x, goal); };

  while(!open.empty()){
    Node cur = open.top(); open.pop();
    if (cur.s.h.q==goal.q && cur.s.h.r==goal.r){
      // reconstruct, ignoring headings in output base path
      std::vector<Hex> path; State st=cur.s; int cost=gscore[cur.s];
      while(!(st.h.q==parent[st].h.q && st.h.r==parent[st].h.r && st.dir==parent[st].dir)){
        path.push_back(st.h);
        st = parent[st];
      }
      path.push_back(start);
      std::reverse(path.begin(), path.end());
      TR.base = {path, cost, true};
      TR.turns = cur.turns;
      return TR;
    }
    for (auto n : neighbors(cur.s.h)){
      if (!g.contains(n) || g.at(n).blocked) continue;
      int step_cost = g.at(n).terrain_cost;
      int ndir = dir_index(cur.s.h, n);
      int add = 0;
      if (cur.s.dir != -1 && ndir != cur.s.dir) add = turn_penalty;
      State Ns{n, ndir};
      int ng = gscore[cur.s] + step_cost + add;
      auto it = gscore.find(Ns);
      if (it==gscore.end() || ng < it->second){
        gscore[Ns]=ng;
        parent[Ns]=cur.s;
        int f = ng + hfun(n);
        open.push(Node{Ns, ng, f, cur.turns + (add>0?1:0)});
      }
    }
  }
  return TR;
}

} // namespace hypergrid
