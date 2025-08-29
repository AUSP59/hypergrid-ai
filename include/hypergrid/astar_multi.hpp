// SPDX-License-Identifier: Apache-2.0
#pragma once
#include "hex.hpp"
#include "astar.hpp"
#include <unordered_set>

namespace hypergrid {

struct MultiGoalResult {
  PathResult path;
  Hex goal_reached{0,0};
};

inline MultiGoalResult astar_nearest_goal(const Grid& g, Hex start, const std::vector<Hex>& goals, double weight=1.0, size_t max_expansions=0){
  if (goals.empty()) return {{}, {0,0}};
  // For heuristic, use distance to nearest goal under L1 on hex metric (min of distances)
  auto hmin = [&](Hex x){
    int best = std::numeric_limits<int>::max();
    for (auto& t : goals) best = std::min(best, hex_distance(x,t));
    return best;
  };
  if (!g.contains(start)) return {{}, {0,0}};
  for (auto& t : goals) if (!g.contains(t)) return {{}, {0,0}};

  struct Node { Hex h; int g; int f; };
  auto cmp = [](const Node& a, const Node& b){ return a.f > b.f; };
  std::priority_queue<Node, std::vector<Node>, decltype(cmp)> open(cmp);
  std::unordered_map<Hex,int,HexHasher,HexEq> gscore;
  std::unordered_map<Hex,Hex,HexHasher,HexEq> parent;

  gscore[start]=0; open.push({start,0,int(weight*hmin(start))});
  size_t pops=0;

  std::unordered_set<long long> goalset;
  auto key=[&](Hex h){ return (long long(h.q)<<32) ^ (long long(h.r)&0xffffffffll); };
  for (auto& t : goals) goalset.insert(key(t));

  while(!open.empty()){
    if (max_expansions && pops>=max_expansions) return {{}, {0,0}};
    Node cur = open.top(); open.pop(); ++pops;
    if (goalset.count(key(cur.h))){
      // reconstruct to this goal
      std::vector<Hex> path; Hex p=cur.h; int cost=gscore[cur.h];
      while(!(p==start)){ path.push_back(p); p=parent[p]; }
      path.push_back(start); std::reverse(path.begin(), path.end());
      return { {path, cost, true}, cur.h };
    }
    for (auto n : neighbors(cur.h)){
      if (!g.contains(n) || g.at(n).blocked) continue;
      long cand = long(gscore[cur.h]) + g.at(n).terrain_cost;
      if (cand < 0 || cand > std::numeric_limits<int>::max()) continue;
      int tentative = int(cand);
      auto it = gscore.find(n);
      if (it==gscore.end() || tentative < it->second){
        gscore[n]=tentative; parent[n]=cur.h;
        open.push({n, tentative, tentative + int(weight*hmin(n))});
      }
    }
  }
  return {{}, {0,0}};
}

} // namespace hypergrid
