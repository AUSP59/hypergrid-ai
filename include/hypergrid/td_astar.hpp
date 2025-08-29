// SPDX-License-Identifier: Apache-2.0
#pragma once
#include "hex.hpp"
#include <queue>
#include <unordered_map>
#include <functional>

namespace hypergrid {

// schedule(h, tmod) -> extra cost (>=0); period defines wrap of tmod in [0,period)
struct TDResult { PathResult base; int time=0; };

inline TDResult td_astar(const Grid& g, Hex start, Hex goal, int period, int t0,
                         std::function<int(Hex,int)> schedule, bool allow_wait=false){
  TDResult TR; TR.base = {{},0,false}; TR.time = 0;
  if (period <= 0) return TR;
  if (!g.contains(start) || !g.contains(goal) || g.at(start).blocked || g.at(goal).blocked) return TR;
  struct State { Hex h; int tmod; };
  struct Node { State s; int g; int f; };
  auto cmp = [](const Node& a, const Node& b){ return a.f > b.f; };
  std::priority_queue<Node, std::vector<Node>, decltype(cmp)> open(cmp);

  struct KeyHash {
    size_t operator()(State const& s) const noexcept {
      return std::hash<long long>{}(((long long)s.h.q<<32) ^ (long long)s.h.r ^ (long long)s.tmod);
    }
  };
  struct KeyEq { bool operator()(State const& a, State const& b) const noexcept { return a.h.q==b.h.q && a.h.r==b.h.r && a.tmod==b.tmod; } };

  std::unordered_map<State,int,KeyHash,KeyEq> gscore;
  std::unordered_map<State,State,KeyHash,KeyEq> parent;
  auto hfun = [&](Hex x){ return hex_distance(x, goal); }; // admissible lower bound (unit costs)

  State S{start, (t0%period+period)%period};
  gscore[S]=0; parent[S]=S;
  open.push(Node{S, 0, hfun(start)});

  while(!open.empty()){
    Node cur = open.top(); open.pop();
    if (cur.s.h==goal){
      // reconstruct ignoring tmods in output
      std::vector<Hex> path; State st=cur.s; int cost=gscore[cur.s];
      while(!(st.h==parent[st].h && st.tmod==parent[st].tmod)){
        path.push_back(st.h);
        st = parent[st];
      }
      path.push_back(start);
      std::reverse(path.begin(), path.end());
      TR.base = {path, cost, true};
      TR.time = t0 + cost;
      return TR;
    }
    for (auto n : neighbors(cur.s.h)){
      // normal moves
      if (!g.contains(n) || g.at(n).blocked) continue;
      int step = g.at(n).terrain_cost;
      int tnext = ( (t0 + gscore[cur.s]) % period + 1 ) % period; // assume each step consumes 1 time unit baseline; scale by terrain cost
      // account for terrain cost as multiple time units
      int extra_time = step - 1; // already consumed 1
      int tmod = ( (tnext + extra_time) % period + period ) % period;
      int extra = schedule(n, tmod);
      int ng = gscore[cur.s] + step + extra;
      State Ns{n, tmod};
      auto it = gscore.find(Ns);
      if (it==gscore.end() || ng < it->second){
        gscore[Ns]=ng; parent[Ns]=cur.s;
        int f = ng + hfun(n);
        open.push(Node{Ns, ng, f});
      }
        }
    // optional wait-in-place (cost 1 time unit)
    if (allow_wait){
      Hex n = cur.s.h;
      int step = 1; int tnext = ( (t0 + gscore[cur.s]) % period + step ) % period;
      int extra = schedule(n, tnext);
      int ng = gscore[cur.s] + step + extra;
      State Ns{n, tnext};
      auto it = gscore.find(Ns);
      if (it==gscore.end() || ng < it->second){
        gscore[Ns]=ng; parent[Ns]=cur.s; int f = ng + hfun(n); open.push(Node{Ns, ng, f}); }
    }
  }
  return TR;
}

} // namespace hypergrid
