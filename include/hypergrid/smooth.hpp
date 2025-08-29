// SPDX-License-Identifier: Apache-2.0
#pragma once
#include "hex.hpp"
#include <vector>

namespace hypergrid {

inline std::vector<Hex> smooth_collinear(const std::vector<Hex>& p){
  if (p.size() <= 2) return p;
  std::vector<Hex> out; out.reserve(p.size());
  out.push_back(p.front());
  for (size_t i=1; i+1<p.size(); ++i){
    Hex a = p[i-1], b = p[i], c = p[i+1];
    int dq1 = b.q - a.q, dr1 = b.r - a.r;
    int dq2 = c.q - b.q, dr2 = c.r - b.r;
    // same direction if increments equal
    if (dq1 == dq2 && dr1 == dr2) continue; // drop middle point
    out.push_back(b);
  }
  out.push_back(p.back());
  return out;
}

} // namespace hypergrid
