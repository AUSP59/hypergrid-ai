// SPDX-License-Identifier: Apache-2.0
#include <new>
#include <vector>
#include <cstring>
#include "hypergrid/hex.hpp"
#include "hypergrid/astar.hpp"
#include "hypergrid/contracts.hpp"
#include "hypergrid/c_api.h"

using namespace hypergrid;

struct hg_grid { Grid g; };

hg_grid* hg_make_uniform_grid(int radius, int terrain_cost){
  try {
    auto grid = make_uniform_grid(radius, terrain_cost);
    hg_grid* out = new (std::nothrow) hg_grid{std::move(grid)};
    return out;
  } catch (...) { return nullptr; }
}

void hg_free_grid(hg_grid* g){ delete g; }

int hg_set_cell(hg_grid* gg, int q, int r, int cost, int blocked){
  if (!gg) return -1;
  Hex h{q,r};
  if (!gg->g.contains(h)) return -2;
  gg->g.at(h).terrain_cost = cost;
  gg->g.at(h).blocked = blocked ? true : false;
  return 0;
}

hg_path_result hg_astar(hg_grid* gg, hg_hex s, hg_hex t){
  hg_path_result R{0,0,nullptr,0};
  if (!gg) return R;
  auto res = hypergrid::astar(gg->g, Hex{s.q,s.r}, Hex{t.q,t.r});
  if (!res.found) return R;
  R.found = 1; R.cost = res.cost; R.path_len = (int)res.path.size();
  R.path = (hg_hex*) std::malloc(sizeof(hg_hex) * (size_t)R.path_len);
  for (int i=0;i<R.path_len;++i){ R.path[i].q = res.path[(size_t)i].q; R.path[i].r = res.path[(size_t)i].r; }
  return R;
}

void hg_free_path_result(hg_path_result* r){
  if (!r) return;
  if (r->path) std::free(r->path);
  r->path = nullptr; r->path_len = 0;
}

extern "C" const char* hg_version_string(){ return HYPERGRID_VERSION_STRING; }
