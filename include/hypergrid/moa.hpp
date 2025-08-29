// SPDX-License-Identifier: Apache-2.0
#pragma once
#include "hex.hpp"
#include <queue>
#include <unordered_map>
#include <vector>
#include <limits>
#include <set>

namespace hypergrid {

struct BiCost { int cost=0; int risk=0; };
inline bool dominates(const BiCost& a, const BiCost& b){
  return (a.cost <= b.cost && a.risk <= b.risk) && (a.cost < b.cost || a.risk < b.risk);
}

struct Label {
  Hex h; int g_cost; int g_risk; int f_cost; // f = g_cost + h_cost (risk heuristic = 0)
  Hex parent;
};
inline bool operator>(const Label& A, const Label& B){
  if (A.f_cost != B.f_cost) return A.f_cost > B.f_cost;
  if (A.g_risk != B.g_risk) return A.g_risk > B.g_risk;
  if (A.h.q != B.h.q) return A.h.q > B.h.q;
  return A.h.r > B.h.r;
}

struct ParetoPath { std::vector<Hex> path; BiCost bicost; };

// risk_provider(h) returns per-cell risk >=0 (0 == no risk).
// pareto_limit caps number of Pareto paths returned to avoid explosion.
inline std::vector<ParetoPath> moa_pareto(const Grid& g, Hex s, Hex t,
                                          std::function<int(Hex)> risk_provider,
                                          size_t label_cap_per_node = 8,
                                          size_t pareto_limit = 8){
  std::vector<ParetoPath> out;
  if (!g.contains(s) || !g.contains(t) || g.at(s).blocked || g.at(t).blocked) return out;

  // For each node, keep a small set of non-dominated (g_cost,g_risk) labels.
  struct KeyHash {
    size_t operator()(const Hex& h) const noexcept {
      return std::hash<long long>{}(((long long)h.q<<32) ^ (long long)h.r);
    }
  };
  std::unordered_map<Hex, std::vector<Label>, KeyHash> labels;
  auto& Ls = labels[s];
  Label init{s, 0, risk_provider(s), hex_distance(s,t), s};
  Ls.push_back(init);

  std::priority_queue<Label, std::vector<Label>, std::greater<Label>> open;
  open.push(init);

  auto insert_label = [&](Hex h, const Label& L)->bool{
    auto& vec = labels[h];
    // Check dominance vs existing
    for (auto it = vec.begin(); it != vec.end(); ){
      BiCost a{L.g_cost, L.g_risk}, b{it->g_cost, it->g_risk};
      if (dominates(b, a)) return false; // new dominated
      if (dominates(a, b)) it = vec.erase(it); else ++it;
    }
    vec.push_back(L);
    // Cap labels per node (keep best by f then risk)
    if (vec.size() > label_cap_per_node){
      std::sort(vec.begin(), vec.end(), [](const Label& A, const Label& B){
        if (A.f_cost != B.f_cost) return A.f_cost < B.f_cost;
        if (A.g_risk != B.g_risk) return A.g_risk < B.g_risk;
        return (A.h.q<A.h.q)?true:false;
      });
      vec.resize(label_cap_per_node);
    }
    return true;
  };

  while(!open.empty() && out.size() < pareto_limit){
    Label cur = open.top(); open.pop();
    if (cur.h.q==t.q && cur.h.r==t.r){
      // reconstruct via parent pointers; note: multiple labels per node, so we reconstruct from current label
      std::vector<Hex> path; path.push_back(t);
      Hex p = cur.parent; Hex u = cur.h;
      std::unordered_map<Hex, Hex, KeyHash> back;
      back[u] = p;
      // We only have parent stored in label; for simplicity, reconstruct walking back using stored parent in this label chain
      // (labels form a tree because each push sets parent to predecessor's Hex).
      while (!(u.q==s.q && u.r==s.r)){
        Hex prev = back[u];
        if (prev.q==u.q && prev.r==u.r) break; // safety
        path.push_back(prev);
        u = prev;
        auto it = labels.find(u);
        if (it==labels.end()) break;
        // find the label whose child is the last 'path.back()' with cost consistent; best-effort
        // (for our simple generation, parent pointers suffice)
        if (u.q==s.q && u.r==s.r) break;
      }
      std::reverse(path.begin(), path.end());
      out.push_back({path, BiCost{cur.g_cost, cur.g_risk}});
      continue;
    }
    for (auto n : neighbors(cur.h)){
      if (!g.contains(n) || g.at(n).blocked) continue;
      int gcost = cur.g_cost + g.at(n).terrain_cost;
      int grisk = cur.g_risk + risk_provider(n);
      Label nxt{n, gcost, grisk, gcost + hex_distance(n,t), cur.h};
      if (insert_label(n, nxt)) open.push(nxt);
    }
  }
  // Deduplicate by costs (best-effort)
  std::vector<ParetoPath> ded;
  std::set<std::pair<int,int>> seen;
  for (auto &P : out){
    auto k = std::make_pair(P.bicost.cost, P.bicost.risk);
    if (seen.insert(k).second) ded.push_back(P);
  }
  return ded;
}

} // namespace hypergrid
