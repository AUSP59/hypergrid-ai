// SPDX-License-Identifier: Apache-2.0
#include <stdexcept>
#include "hypergrid/c_api.h"

static void run_c_api(){
  hg_grid* g = hg_make_uniform_grid(2, 1);
  if (!g) throw std::runtime_error("c api grid null");
  hg_hex s{0,0}, t{2,-2};
  hg_path_result r = hg_astar(g, s, t);
  if (!r.found || r.path_len<=0) throw std::runtime_error("c api no path");
  hg_free_path_result(&r);
  hg_free_grid(g);
}
struct _auto_capi { _auto_capi(){ run_c_api(); } } _inst_capi;
