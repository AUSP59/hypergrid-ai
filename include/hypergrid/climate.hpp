// SPDX-License-Identifier: Apache-2.0
#pragma once
#include "hex.hpp"

namespace hypergrid {

struct ClimateState {
  std::unordered_map<Hex, double, HexHasher, HexEq> temp;
  std::unordered_map<Hex, double, HexHasher, HexEq> moisture;
};

inline ClimateState climate_step(const Grid& g, const ClimateState& s, double alpha=0.1) {
  ClimateState out = s;
  auto avg_nb = [&](auto& map, Hex h){
    double sum = 0.0; int cnt=0;
    for (auto n : neighbors(h)) if (g.contains(n) && !g.at(n).blocked) { sum += map.at(n); ++cnt; }
    return cnt ? sum / cnt : map.at(h);
  };
  for (int r=-g.radius; r<=g.radius; ++r) {
    for (int q=-g.radius; q<=g.radius; ++q) {
      Hex h{q,r};
      if (!g.contains(h) || g.at(h).blocked) continue;
      out.temp[h] = (1.0 - alpha) * s.temp.at(h) + alpha * avg_nb(s.temp, h);
      out.moisture[h] = (1.0 - alpha) * s.moisture.at(h) + alpha * avg_nb(s.moisture, h);
    }
  }
  return out;
}

} // namespace hypergrid


#ifdef HYPERGRID_ENABLE_PARALLEL
#include <thread>
#include <future>
inline ClimateState climate_step_parallel(const Grid& g, const ClimateState& s, double alpha=0.1, int workers=0) {
  if (workers<=0) workers = std::max(1u, std::thread::hardware_concurrency());
  ClimateState out = s;
  auto avg_nb = [&](auto& map, Hex h){
    double sum = 0.0; int cnt=0;
    for (auto n : neighbors(h)) if (g.contains(n) && !g.at(n).blocked) { sum += map.at(n); ++cnt; }
    return cnt ? sum / cnt : map.at(h);
  };
  std::vector<std::future<void>> fut;
  int R = g.radius;
  for (int wi=0; wi<workers; ++wi){
    fut.push_back(std::async(std::launch::async, [&, wi]{
      for (int r=-R+wi; r<=R; r+=workers) {
        for (int q=-R; q<=R; ++q) {
          Hex h{q,r};
          if (!g.contains(h) || g.at(h).blocked) continue;
          out.temp[h] = (1.0 - alpha) * s.temp.at(h) + alpha * avg_nb(s.temp, h);
          out.moisture[h] = (1.0 - alpha) * s.moisture.at(h) + alpha * avg_nb(s.moisture, h);
        }
      }
    }));
  }
  for (auto& f : fut) f.get();
  return out;
}
#endif


#ifdef HYPERGRID_USE_OPENMP
#include <omp.h>
inline ClimateState climate_step_parallel_omp(const Grid& g, const ClimateState& s, double alpha=0.1) {
  ClimateState out = s;
  auto avg_nb = [&](auto& map, Hex h){
    double sum = 0.0; int cnt=0;
    for (auto n : neighbors(h)) if (g.contains(n) && !g.at(n).blocked) { sum += map.at(n); ++cnt; }
    return cnt ? sum / cnt : map.at(h);
  };
  int R = g.radius;
#pragma omp parallel for schedule(static)
  for (int r=-R; r<=R; ++r) {
    for (int q=-R; q<=R; ++q) {
      Hex h{q,r};
      if (!g.contains(h) || g.at(h).blocked) continue;
      out.temp[h] = (1.0 - alpha) * s.temp.at(h) + alpha * avg_nb(s.temp, h);
      out.moisture[h] = (1.0 - alpha) * s.moisture.at(h) + alpha * avg_nb(s.moisture, h);
    }
  }
  return out;
}
#endif
