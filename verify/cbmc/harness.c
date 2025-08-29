// SPDX-License-Identifier: Apache-2.0
#include <assert.h>
#include <hypergrid/c_api.h>
int main(){
  int w = 5, h = 5;
  int len = hg_astar_path_length(w,h,0,0,4,4);
  assert(len >= 0);
  return 0;
}
