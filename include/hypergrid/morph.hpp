// SPDX-License-Identifier: Apache-2.0
#pragma once
#include <vector>
#include <algorithm>
namespace hypergrid {
inline void dilate_mask_pg(std::vector<unsigned char>& mask, int W, int H, int radius){
  if (radius<=0) return;
  std::vector<unsigned char> out(W*H, 0);
  for (int j=0;j<H;++j){
    for (int i=0;i<W;++i){
      if (mask[j*W+i]){
        for (int dj=-radius; dj<=radius; ++dj){
          for (int di=-radius; di<=radius; ++di){
            int x=i+di, y=j+dj;
            if (x>=0 && x<W && y>=0 && y<H) out[y*W+x] = 255;
          }
        }
      }
    }
  }
  mask.swap(out);
}
} // namespace hypergrid
