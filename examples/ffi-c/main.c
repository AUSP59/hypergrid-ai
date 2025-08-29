// SPDX-License-Identifier: Apache-2.0
#include "hypergrid/c_api.h"
#include <stdio.h>
int main(){
  hg_grid* g = hg_make_uniform_grid(2,1);
  hg_hex s = {0,0}, t = {2,-2};
  hg_path_result r = hg_astar(g, s, t);
  printf("found=%d cost=%d path_len=%d\n", r.found, r.cost, r.path_len);
  hg_free_path_result(&r); hg_free_grid(g);
  return 0;
}
