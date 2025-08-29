\
// SPDX-License-Identifier: Apache-2.0
#pragma once
#include "hex.hpp"
#include <vector>
#include <map>
#include <queue>
#include <limits>

namespace hypergrid {

struct Interval { int start; int end; }; // inclusive times allowed [start,end]
struct SIPPCell { std::vector<Interval> safe; }; // sorted, merged
struct SIPPResult { PathResult base; int time_end=0; };

inline SIPPResult sipp_plan(const Grid& g, Hex s, Hex t, int t0,
                            const std::map<Hex,SIPPCell,HexLess>& cells, bool allow_wait=true){
  SIPPResult R; R.base = {{},0,false}; R.time_end=t0;
  auto hfun=[&](Hex x){ return hex_distance(x,t); };
  struct State { Hex h; int t; int g; int f; };
  auto cmp=[](const State&a,const State&b){ return a.f>b.f || (a.f==b.f && a.g>b.g); };
  std::priority_queue<State,std::vector<State>,decltype(cmp)> open(cmp);
  std::map<std::pair<Hex,int>, std::pair<Hex,int>> parent; // (h,t)->(ph,pt)

  auto allowed=[&](Hex h, int tt)->bool{
    auto it = cells.find(h);
    if (it==cells.end()) return true; // no constraints
    for (auto iv : it->second.safe){ if (tt>=iv.start && tt<=iv.end) return true; }
    return false;
  };

  if (!allowed(s,t0) || g.at(s).blocked || g.at(t).blocked) return R;
  open.push(State{s,t0,0,hfun(s)});
  parent[{s,t0}]={s,t0};
  while(!open.empty()){
    auto cur=open.top(); open.pop();
    if (cur.h==t){ // reconstruct time-aware path
      std::vector<Hex> path; std::pair<Hex,int> st{cur.h, cur.t};
      int cost = cur.g;
      while(!(st.first==parent[st].first && st.second==parent[st].second)){
        path.push_back(st.first);
        st = parent[st];
      }
      path.push_back(s); std::reverse(path.begin(), path.end());
      R.base={path, cost, true}; R.time_end=cur.t; return R;
    }
    // moves
    for (auto n: neighbors(cur.h)){
      if (!g.contains(n) || g.at(n).blocked) continue;
      int step = g.at(n).terrain_cost;
      int tnext = cur.t + step;
      if (!allowed(n, tnext)) continue;
      int g2 = cur.g + step; int f2 = g2 + hfun(n);
      if (!parent.count({n,tnext})){ parent[{n,tnext}]={cur.h,cur.t}; open.push(State{n,tnext,g2,f2}); }
    }
    if (allow_wait){
      int tnext = cur.t + 1;
      if (allowed(cur.h, tnext) && !parent.count({cur.h,tnext})){
        int g2 = cur.g + 1; int f2 = g2 + hfun(cur.h);
        parent[{cur.h,tnext}]={cur.h,cur.t}; open.push(State{cur.h,tnext,g2,f2});
      }
    }
  }
  return R;
}

} // namespace hypergrid
