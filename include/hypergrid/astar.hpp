// SPDX-License-Identifier: Apache-2.0
#pragma once
#include "hex.hpp"
#include "metrics.hpp"
#include <queue>
#include <unordered_map>
#include <functional>

namespace hypergrid {

struct PathResult {
  std::vector<Hex> path;
  int cost = 0;
  bool found = false;
};

inline size_t hex_hash(const Hex& h) noexcept {
  return (static_cast<size_t>(h.q) << 32) ^ static_cast<size_t>(h.r);
}

struct HexHasher { size_t operator()(const Hex& h) const noexcept { return hex_hash(h); } };
struct HexEq { bool operator()(const Hex& a, const Hex& b) const noexcept { return a==b; } };

inline PathResult astar(const Grid& g, Hex start, Hex goal) {
  return astar_weighted(g, start, goal, 1.0, 0);
}

inline PathResult astar_weighted(const Grid& g, Hex start, Hex goal, double weight, size_t max_expansions) {
  if (!g.contains(start) || !g.contains(goal)) return {{},0,false};
  if (g.at(start).blocked || g.at(goal).blocked) return {{},0,false};

  struct Node { Hex h; int g; int f; };
  auto cmp = [](const Node& a, const Node& b){ return a.f > b.f; };
  std::priority_queue<Node, std::vector<Node>, decltype(cmp)> open(cmp);

  std::unordered_map<Hex, int, HexHasher, HexEq> gscore;
  std::unordered_map<Hex, Hex, HexHasher, HexEq> parent;
  auto hfun = [&](Hex x){ return hex_distance(x, goal); };

  gscore[start] = 0;
  int hf0 = static_cast<int>(weight * hfun(start));
  open.push({start,0,hf0});

  size_t expansions_on_pop = 0;

  while (!open.empty()) {
    if (max_expansions && expansions_on_pop >= max_expansions) return {{},0,false};
    Node cur = open.top(); open.pop();
    ++expansions_on_pop;

    if (cur.h == goal) {
      std::vector<Hex> path;
      Hex p = goal;
      int cost = gscore[goal];
      while (!(p == start)) { path.push_back(p); p = parent[p]; }
      path.push_back(start);
      std::reverse(path.begin(), path.end());
      return {path, cost, true};
    }
    for (const auto& n : neighbors(cur.h)) {
      if (!g.contains(n)) continue;
      const auto& cell = g.at(n);
      if (cell.blocked) continue;
      long cand = static_cast<long>(gscore[cur.h]) + cell.terrain_cost;
      if (cand < 0 || cand > std::numeric_limits<int>::max()) continue;
      int tentative = static_cast<int>(cand);
      auto it = gscore.find(n);
      if (it == gscore.end() || tentative < it->second) {
        gscore[n] = tentative;
        parent[n] = cur.h;
        int hf = static_cast<int>(weight * hfun(n));
        open.push({n, tentative, tentative + hf});
      }
    }
  }
  return {{},0,false};
}

