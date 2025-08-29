\
// SPDX-License-Identifier: Apache-2.0
#include <cstdio>
#include <stdexcept>
#include "hypergrid/hex.hpp"
#include "hypergrid/alt.hpp"
#include "hypergrid/alt_cache.hpp"
using namespace hypergrid;
static void run_alt_cache(){
  auto g = make_uniform_grid(2,1);
  auto S = build_landmarks(g, 3);
  save_alt_cache(g, S, "tmp.alt");
  auto L = load_alt_cache_or_empty(g, "tmp.alt");
  Hex s{0,0}, t{2,-2};
  if (S.h(s,t) != L.h(s,t)) throw std::runtime_error("ALT cache heuristic mismatch");
  std::remove("tmp.alt");
}
struct _auto_altc { _auto_altc(){ run_alt_cache(); } } _inst_altc;
