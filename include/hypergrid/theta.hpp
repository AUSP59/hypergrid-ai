// SPDX-License-Identifier: Apache-2.0
#pragma once
#include "hex.hpp"
#include <queue>
#include <unordered_map>
#include <cmath>

namespace hypergrid {

struct Cube { double x; double y; double z; };
inline Cube axial_to_cube(Hex h){ return Cube{double(h.q), -double(h.q+h.r), double(h.r)}; }
inline Hex cube_round(Cube c){
  long rx = std::lround(c.x), ry = std::lround(c.y), rz = std::lround(c.z);
  double dx = std::fabs(rx - c.x), dy = std::fabs(ry - c.y), dz = std::fabs(rz - c.z);
  if (dx > dy && dx > dz) rx = -ry - rz;
  else if (dy > dz) ry = -rx - rz;
  else rz = -rx - ry;
  return Hex{int(rx), int(rz)};
}
inline std::vector<Hex> hex_linedraw(Hex a, Hex b){
  int N = hex_distance(a,b);
  std::vector<Hex> out; out.reserve(N+1);
  Cube ac = axial_to_cube(a), bc = axial_to_cube(b);
  for (int i=0; i<=N; ++i){
    double t = N==0? 0.0 : (double)i / double(N);
    Cube c{ ac.x + (bc.x-ac.x)*t, ac.y + (bc.y-ac.y)*t, ac.z + (bc.z-ac.z)*t };
    out.push_back(cube_round(c));
  }
  return out;
}
inline bool line_clear(const Grid& g, Hex a, Hex b){
  auto L = hex_linedraw(a,b);
  for (auto h : L){
    if (!g.contains(h)) return false;
    if (g.at(h).blocked) return false;
  }
  return true;
}

inline PathResult theta_star(const Grid& g, Hex start, Hex goal){
  if (!g.contains(start) || !g.contains(goal) || g.at(start).blocked || g.at(goal).blocked) return {{},0,false};
  struct Node{ Hex h; int g; int f; };
  auto cmp = [](const Node& A, const Node& B){ return (A.f > B.f) || (A.f==B.f && (A.g > B.g)); };
  std::priority_queue<Node, std::vector<Node>, decltype(cmp)> open(cmp);
  std::unordered_map<Hex,int,HexHasher,HexEq> gscore;
  std::unordered_map<Hex,Hex,HexHasher,HexEq> parent;
  auto hfun = [&](Hex x){ return hex_distance(x, goal); };

  gscore[start]=0; parent[start]=start;
  open.push({start, 0, hfun(start)});

  while(!open.empty()){
    Node cur = open.top(); open.pop();
    if (cur.h == goal){
      std::vector<Hex> path; Hex p=goal; int cost=gscore[goal];
      while (!(p==parent[p])){ path.push_back(p); p = parent[p]; }
      path.push_back(start); std::reverse(path.begin(), path.end());
      return {path, cost, true};
    }
    for (auto n : neighbors(cur.h)){
      if (!g.contains(n) || g.at(n).blocked) continue;
      int tentative = gscore[cur.h] + g.at(n).terrain_cost;
      Hex pr = parent[cur.h];
      if (!(pr==cur.h) && line_clear(g, pr, n)){
        int alt = gscore[pr] + g.at(n).terrain_cost * hex_distance(pr, n); // sum of costs along line approximated by step cost * distance
        // In uniform-cost grids terrain_cost is constant; in varying-cost, we stay conservative with neighbor expansion fallback
        if (alt < tentative) tentative = alt, parent[n] = pr;
      }
      auto it = gscore.find(n);
      if (it==gscore.end() || tentative < it->second){
        if (parent.find(n)==parent.end()) parent[n] = cur.h;
        gscore[n] = tentative;
        open.push({n, tentative, tentative + hfun(n)});
      }
    }
  }
  return {{},0,false};
}

} // namespace hypergrid
