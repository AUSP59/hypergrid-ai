// SPDX-License-Identifier: Apache-2.0
#pragma once
#include "hex.hpp"
namespace hypergrid {
struct TieBreak {
  // Sort by f, then g (greater better), then h (smaller better), then coords for determinism.
  static bool less(int fa,int ga,int ha, Hex a, int fb,int gb,int hb, Hex b){
    if (fa!=fb) return fa>fb;      // for std::priority_queue (max-heap comparator)
    if (ga!=gb) return ga<gb;      // prefer larger g => smaller when reversed
    if (ha!=hb) return ha>hb;      // prefer smaller h
    if (a.q!=b.q) return a.q>b.q;  // deterministic
    return a.r>b.r;
  }
};
} // namespace hypergrid
