\
// SPDX-License-Identifier: Apache-2.0
#pragma once
#include "hex.hpp"
#include "astar.hpp"
#include <vector>
#include <unordered_map>
#include <limits>
#include <optional>

namespace hypergrid {

struct Segment { std::vector<Hex> path; int cost=0; bool found=false; };
struct Route { std::vector<Hex> path; int cost=0; bool found=false; };

inline Segment shortest_segment(const Grid& g, Hex a, Hex b){
  auto r = astar(g, a, b);
  Segment s; s.found = r.found; s.cost = r.cost; s.path = r.path;
  return s;
}

inline Route route_ordered(const Grid& g, Hex start, const std::vector<Hex>& wpts, Hex goal){
  Route R; R.found=false; R.cost=0; std::vector<Hex> agg;
  Hex cur = start;
  auto append = [&](const std::vector<Hex>& p){
    if (agg.empty()) { agg = p; return; }
    for (size_t i=1;i<p.size();++i) agg.push_back(p[i]);
  };
  for (auto w : wpts){
    auto s = shortest_segment(g, cur, w);
    if (!s.found) return R;
    R.cost += s.cost; append(s.path); cur = w;
  }
  auto s = shortest_segment(g, cur, goal);
  if (!s.found) return R;
  R.cost += s.cost; append(s.path); R.path = std::move(agg); R.found=true; return R;
}

// Held–Karp for path variant: fixed start and fixed end, visit all waypoints
inline Route route_unordered(const Grid& g, Hex start, const std::vector<Hex>& wpts, Hex goal){
  Route R; R.found=false; R.cost=0;
  int m = (int)wpts.size();
  // Build pairwise costs and paths between nodes [0..m+1] (0=start, 1..m waypoints, m+1=goal)
  std::vector<Hex> nodes; nodes.reserve(m+2); nodes.push_back(start);
  for (auto w : wpts) nodes.push_back(w); nodes.push_back(goal);
  int N = m + 2;
  std::vector<int> dist(N*N, std::numeric_limits<int>::max()/4);
  std::vector<std::vector<Hex>> paths(N*N);
  auto idx=[&](int i,int j){ return i*N+j; };
  for (int i=0;i<N;i++){
    for (int j=0;j<N;j++){
      if (i==j) { dist[idx(i,j)]=0; continue; }
      auto s = shortest_segment(g, nodes[i], nodes[j]);
      if (!s.found) return R; // no feasible complete tour
      dist[idx(i,j)] = s.cost;
      paths[idx(i,j)] = std::move(s.path);
    }
  }
  // DP: mask over waypoints 1..m (exclude start=0 and goal=m+1). DP[mask][i] = min cost to reach node i having visited mask, starting at 0.
  int W = m;
  int MAXM = 20; // sanity cap
  if (W > MAXM) return R; // too many waypoints for exact solver
  int SZ = 1<<W;
  std::vector<int> DP(SZ * N, std::numeric_limits<int>::max()/4);
  std::vector<int> PREV(SZ * N, -1);
  auto at=[&](int mask, int i){ return DP[mask*N + i]; };
  auto set=[&](int mask, int i, int v){ DP[mask*N + i]=v; };
  auto setprev=[&](int mask, int i, int p){ PREV[mask*N + i]=p; };
  set(0, 0, 0);
  for (int mask=0; mask<SZ; ++mask){
    for (int i=0; i<=W; ++i){ // i in 0..W (exclude goal index m+1 during DP)
      int dpi = DP[mask*N + i];
      if (dpi >= std::numeric_limits<int>::max()/8) continue;
      // try to go to an unvisited waypoint j in 1..W
      for (int j=1; j<=W; ++j){
        if (mask & (1<<(j-1))) continue;
        int nmask = mask | (1<<(j-1));
        int cand = dpi + dist[idx(i, j)];
        if (cand < DP[nmask*N + j]){
          DP[nmask*N + j] = cand; PREV[nmask*N + j] = i;
        }
      }
    }
  }
  // Finish at goal (m+1)
  int full = SZ - 1;
  int best = std::numeric_limits<int>::max()/4, best_last=-1;
  for (int i=0;i<=W;i++){
    int dpi = DP[full*N + i];
    if (dpi >= std::numeric_limits<int>::max()/8) continue;
    int cand = dpi + dist[idx(i, W+1)];
    if (cand < best){ best=cand; best_last=i; }
  }
  if (best >= std::numeric_limits<int>::max()/8) return R;
  // Reconstruct order
  std::vector<int> order; order.push_back(W+1); // goal
  int mask = full, cur = best_last;
  order.push_back(cur);
  while (!(mask==0 && cur==0)){
    int prev = PREV[mask*N + cur];
    if (cur>=1 && cur<=W) mask &= ~(1<<(cur-1));
    cur = prev;
    order.push_back(cur);
    if (order.size() > (size_t)N+5){ break; } // guard
  }
  std::reverse(order.begin(), order.end()); // now nodes sequence from start->...->goal
  // Stitch paths
  std::vector<Hex> agg;
  for (size_t k=1; k<order.size(); ++k){
    auto& seg = paths[idx(order[k-1], order[k])];
    if (agg.empty()) { agg = seg; }
    else { for (size_t t=1; t<seg.size(); ++t) agg.push_back(seg[t]); }
  }
  R.found=true; R.cost=best; R.path=std::move(agg);
  return R;
}

} // namespace hypergrid
