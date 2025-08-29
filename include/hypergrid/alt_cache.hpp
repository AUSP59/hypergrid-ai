\
// SPDX-License-Identifier: Apache-2.0
#pragma once
#include <string>
#include <vector>
#include <cstdint>
#include <fstream>
#include "alt.hpp"
#include "map_io.hpp"

namespace hypergrid {

inline uint32_t crc32_bytes(const unsigned char* data, size_t len){
  uint32_t crc = 0xFFFFFFFFu;
  for (size_t i=0; i<len; ++i){
    crc ^= data[i];
    for (int k=0;k<8;++k){
      uint32_t mask = -(crc & 1u);
      crc = (crc >> 1) ^ (0xEDB88320u & mask);
    }
  }
  return ~crc;
}

struct AltCacheHeader {
  char magic[4]; // 'A','L','T','1'
  uint32_t map_crc;
  uint32_t radius;
  uint32_t k;
};

inline LandmarkSet load_alt_cache_or_empty(const Grid& g, const std::string& path){
  std::ifstream in(path, std::ios::binary);
  if (!in) return LandmarkSet{};
  AltCacheHeader H{};
  in.read(reinterpret_cast<char*>(&H), sizeof(H));
  if (!in || !(H.magic[0]=='A'&&H.magic[1]=='L'&&H.magic[2]=='T'&&H.magic[3]=='1')) return LandmarkSet{};
  // compute current map crc from binary save
  auto bin = save_map_bin(g);
  uint32_t crc = crc32_bytes(bin.data(), bin.size());
  if (H.map_crc != crc || H.radius != (uint32_t)g.radius) return LandmarkSet{};
  LandmarkSet S;
  S.data.reserve(H.k);
  for (uint32_t i=0;i<H.k;i++){
    Hex L; in.read(reinterpret_cast<char*>(&L), sizeof(L));
    uint32_t count=0; in.read(reinterpret_cast<char*>(&count), sizeof(count));
    LandmarkDistances ld; ld.L = L;
    for (uint32_t j=0;j<count;j++){
      Hex h; int v;
      in.read(reinterpret_cast<char*>(&h), sizeof(h));
      in.read(reinterpret_cast<char*>(&v), sizeof(v));
      ld.dist.emplace(h, v);
    }
    S.data.push_back(std::move(ld));
  }
  return S;
}

inline void save_alt_cache(const Grid& g, const LandmarkSet& S, const std::string& path){
  auto bin = save_map_bin(g);
  uint32_t crc = crc32_bytes(bin.data(), bin.size());
  AltCacheHeader H{{'A','L','T','1'}, crc, (uint32_t)g.radius, (uint32_t)S.k()};
  std::ofstream out(path, std::ios::binary);
  out.write(reinterpret_cast<const char*>(&H), sizeof(H));
  for (auto& ld : S.data){
    out.write(reinterpret_cast<const char*>(&ld.L), sizeof(ld.L));
    uint32_t count = (uint32_t)ld.dist.size();
    out.write(reinterpret_cast<const char*>(&count), sizeof(count));
    for (auto& kv : ld.dist){
      auto h = kv.first; int v = kv.second;
      out.write(reinterpret_cast<const char*>(&h), sizeof(h));
      out.write(reinterpret_cast<const char*>(&v), sizeof(v));
    }
  }
}

} // namespace hypergrid
