// SPDX-License-Identifier: Apache-2.0
#pragma once
#include "hex.hpp"
#include <cmath>

namespace hypergrid {

struct PolicyResult {
  std::unordered_map<Hex, Hex, HexHasher, HexEq> policy; // best neighbor
  std::unordered_map<Hex, double, HexHasher, HexEq> value;
};

inline PolicyResult value_iteration(const Grid& g, double gamma=0.95, double epsilon=1e-4) {
  // reward = -terrain_cost; blocked cells excluded
  std::unordered_map<Hex, double, HexHasher, HexEq> V;
  // init zeros
  for (int r=-g.radius; r<=g.radius; ++r) {
    for (int q=-g.radius; q<=g.radius; ++q) {
      Hex h{q,r};
      if (!g.contains(h) || g.at(h).blocked) continue;
      V[h] = 0.0;
    }
  }
  auto actions = [&](Hex h){
    std::vector<Hex> out;
    for (auto n : neighbors(h)) if (g.contains(n) && !g.at(n).blocked) out.push_back(n);
    return out;
  };

  while (true) {
    double delta = 0.0;
    for (auto& kv : V) {
      Hex h = kv.first;
      double best = -1e18;
      for (auto n : actions(h)) {
        double rwd = -static_cast<double>(g.at(n).terrain_cost);
        best = std::max(best, rwd + gamma * V[n]);
      }
      double newv = best;
      delta = std::max(delta, std::fabs(newv - kv.second));
      kv.second = newv;
    }
    if (delta < epsilon) break;
  }

  std::unordered_map<Hex, Hex, HexHasher, HexEq> P;
  for (auto& kv : V) {
    Hex h = kv.first;
    double best = -1e18; Hex bestn = h;
    for (auto n : actions(h)) {
      double rwd = -static_cast<double>(g.at(n).terrain_cost);
      double score = rwd + gamma * V[n];
      if (score > best) { best = score; bestn = n; }
    }
    P[h] = bestn;
  }
  return {std::move(P), std::move(V)};
}

} // namespace hypergrid
