// SPDX-License-Identifier: Apache-2.0
#pragma once
#include <vector>
#include <cstdint>

namespace hypergrid {

struct Bloom {
  std::vector<uint8_t> bits;
  size_t m=0, k=0;
  Bloom(size_t m_bits, size_t k_hash): bits((m_bits+7)/8,0), m(m_bits), k(k_hash) {}
  inline void add(uint64_t h){
    for (size_t i=0;i<k;i++){
      uint64_t idx = (h + 0x9e3779b97f4a7c15ULL*i) % m;
      bits[idx>>3] |= (1u << (idx & 7));
    }
  }
  inline bool test(uint64_t h) const {
    for (size_t i=0;i<k;i++){
      uint64_t idx = (h + 0x9e3779b97f4a7c15ULL*i) % m;
      if (!(bits[idx>>3] & (1u << (idx & 7)))) return false;
    }
    return true;
  }
};

} // namespace hypergrid
