// SPDX-License-Identifier: Apache-2.0
#pragma once
#include <vector>
#include <fstream>
#include <unordered_set>
#include "hex.hpp"

namespace hypergrid {

inline void render_ppm(const Grid& g, const std::vector<Hex>& path, const std::string& file){
  // Simple square rasterization of axial coordinates onto an offset grid.
  int R = g.radius;
  int W = 2*R+1, H = 2*R+1;
  std::unordered_set<long long> is_path;
  auto key=[&](Hex h){ return (static_cast<long long>(h.q)<<32) ^ (h.r & 0xffffffffll); };
  for (auto h : path) is_path.insert(key(h));

  std::ofstream out(file, std::ios::binary);
  out << "P6\n" << W << " " << H << "\n255\n";
  for (int y=0;y<H;++y){
    for (int x=0;x<W;++x){
      Hex h{x-R, y-R};
      unsigned char r=230,gc=230,b=230; // background
      if (!g.contains(h) || g.at(h).blocked){ r=40; gc=40; b=40; }
      else {
        int c = g.at(h).terrain_cost;
        r = (unsigned char)std::min(255, 50 + c*20);
        gc = (unsigned char)std::min(255, 200 - c*10);
        b = (unsigned char)std::min(255, 50 + c*5);
      }
      if (is_path.count(key(h))) { r=255; gc=32; b=32; } // path in red
      out.write(reinterpret_cast<char*>(&r),1);
      out.write(reinterpret_cast<char*>(&gc),1);
      out.write(reinterpret_cast<char*>(&b),1);
    }
  }
}
} // namespace hypergrid
