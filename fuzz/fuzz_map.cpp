\
// SPDX-License-Identifier: Apache-2.0
#include <cstdint>
#include <cstddef>
#include "hypergrid/map_io.hpp"

extern "C" int LLVMFuzzerTestOneInput(const uint8_t *Data, size_t Size) {
  try {
    std::vector<unsigned char> v(Data, Data+Size);
    // Try parse as BIN; if not, try as text
    try { auto g = hypergrid::load_map_bin(v); (void)g; } catch(...) {}
    std::string s((const char*)Data, (const char*)Data + Size);
    try {
      std::vector<std::string> lines;
      std::istringstream iss(s);
      std::string l; while(std::getline(iss,l)) lines.push_back(l);
      auto g = (lines.size()>0 && lines[0].find("RLE=1")!=std::string::npos) ? hypergrid::load_map_rle_from_lines(lines) : hypergrid::load_map_from_lines(lines);
      (void)g;
    } catch(...) {}
  } catch(...) {}
  return 0;
}
