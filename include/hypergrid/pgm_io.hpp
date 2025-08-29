\
// SPDX-License-Identifier: Apache-2.0
#pragma once
#include <string>
#include <vector>
#include <stdexcept>
#include <sstream>
#include <cctype>
#include <algorithm>
#include "hex.hpp"
#include "map_io.hpp"

namespace hypergrid {

struct PgmImage {
  int w=0, h=0, maxv=255;
  std::vector<int> pix; // row-major, 0..maxv
  bool binary=false;
};

inline PgmImage parse_pgm(const std::vector<unsigned char>& bytes){
  PgmImage img;
  auto skip_ws_comments = [&](const std::string& s, size_t& i){
    while (i < s.size()){
      if (std::isspace((unsigned char)s[i])) { ++i; continue; }
      if (s[i] == '#'){ while (i < s.size() && s[i] != '\n') ++i; continue; }
      break;
    }
  };
  if (bytes.size()<2) throw std::invalid_argument("pgm too small");
  if (bytes[0]=='P' && (bytes[1]=='2' || bytes[1]=='5')){
    img.binary = (bytes[1]=='5');
  } else {
    throw std::invalid_argument("not a P2/P5 PGM");
  }
  // Parse header as text until pixel data
  std::string s(bytes.begin(), bytes.end());
  size_t i=2;
  skip_ws_comments(s,i);
  // width height
  std::string tok;
  auto read_int = [&](int& out){
    skip_ws_comments(s,i);
    if (i>=s.size()) throw std::invalid_argument("pgm header truncated");
    size_t j=i;
    while (j<s.size() && (std::isdigit((unsigned char)s[j]) || s[j]=='-')) ++j;
    if (j==i) throw std::invalid_argument("pgm expected int");
    out = std::stoi(s.substr(i, j-i));
    i = j;
  };
  read_int(img.w); read_int(img.h); read_int(img.maxv);
  if (img.w<=0 || img.h<=0 || img.maxv<=0) throw std::invalid_argument("pgm bad header values");
  // Move to pixel start
  if (img.binary){
    // Skip single whitespace
    if (i>=s.size()) throw std::invalid_argument("pgm missing pixel data");
    unsigned char b = (unsigned char)s[i];
    if (std::isspace(b)) ++i;
    size_t off = i;
    size_t need = (size_t)img.w * (size_t)img.h;
    if (off + need > bytes.size()) throw std::invalid_argument("pgm pixel data truncated");
    img.pix.resize(need);
    for (size_t k=0;k<need;++k) img.pix[k] = bytes[off+k];
  } else {
    // ASCII pixels
    img.pix.reserve((size_t)img.w*img.h);
    int val=0;
    for (int k=0;k<img.w*img.h;k++){
      read_int(val);
      if (val<0 || val>img.maxv) throw std::invalid_argument("pgm pixel out of range");
      img.pix.push_back(val);
    }
  }
  return img;
}

// Map a PGM NxN to a radius-R hex grid: N must be 2R+1. Pixel (i,j) maps to hex (q=i-R, r=j-R).
inline Grid grid_from_pgm(const PgmImage& img, int cost_scale=10){
  if (img.w != img.h) throw std::invalid_argument("pgm must be square (NxN)");
  int N = img.w;
  if ((N % 2) != 1) throw std::invalid_argument("pgm N must be odd (2R+1)");
  int R = (N - 1) / 2;
  Grid g = make_uniform_grid(R, 1);
  for (int j=0;j<N;++j){
    for (int i=0;i<N;++i){
      int q = i - R, r = j - R;
      Hex h{q,r}; if (!g.contains(h)) continue;
      int px = img.pix[j*N + i];
      auto& c = g.at(h);
      if (px == 0) { c.blocked = true; c.terrain_cost = 1; }
      else {
        c.blocked = false;
        // Map 1..maxv -> cost 1..(1+cost_scale)
        int cost = 1 + (px * cost_scale) / img.maxv;
        if (cost < 1) cost = 1;
        c.terrain_cost = cost;
      }
    }
  }
  return g;
}

inline std::vector<unsigned char> pgm_from_grid(const Grid& g){
  int N = 2*g.radius + 1;
  int maxv = 255;
  std::vector<unsigned char> bytes;
  std::ostringstream hdr;
  hdr << "P5\n" << N << " " << N << "\n" << maxv << "\n";
  auto hs = hdr.str();
  bytes.insert(bytes.end(), hs.begin(), hs.end());
  // find max cost among non-blocked to scale
  int mc = 1;
  for (int r=-g.radius;r<=g.radius;++r) for (int q=-g.radius;q<=g.radius;++q){
    Hex h{q,r}; if (!g.contains(h)) continue;
    auto& c = g.at(h); if (!c.blocked && c.terrain_cost > mc) mc = c.terrain_cost;
  }
  for (int j=0;j<N;++j){
    for (int i=0;i<N;++i){
      Hex h{i-g.radius, j-g.radius};
      unsigned char v = 0; // default black for outside or blocked
      if (g.contains(h)){
        auto& c = g.at(h);
        if (c.blocked) v = 0;
        else {
          int scaled = (c.terrain_cost * maxv) / mc;
          if (scaled < 1) scaled = 1;
          if (scaled > 255) scaled = 255;
          v = (unsigned char)scaled;
        }
      }
      bytes.push_back(v);
    }
  }
  return bytes;
}

} // namespace hypergrid
