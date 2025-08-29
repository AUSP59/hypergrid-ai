\
// SPDX-License-Identifier: Apache-2.0
#include <string>
#include <vector>
#include "hypergrid/map_io.hpp"
#include "hypergrid/pgm_io.hpp"
extern "C" int LLVMFuzzerTestOneInput(const uint8_t *Data, size_t Size) {
  std::string s((const char*)Data, (const char*)Data + Size);
  try {
    // try parse as map in different formats
    if (Size>4 && s[0]=='H'&&s[1]=='G'&&s[2]=='M'&&s[3]=='1'){ std::vector<unsigned char> b(s.begin(), s.end()); auto g=hypergrid::load_map_bin(b); (void)g.w; }
    else if (Size>1 && s[0]=='P' && (s[1]=='2'||s[1]=='5')){ std::vector<unsigned char> b(s.begin(), s.end()); auto img=hypergrid::parse_pgm(b); auto g = hypergrid::grid_from_pgm(img,10); (void)g.w; }
    else { std::vector<std::string> lines; std::string l; for(char c: s){ if(c=='\n'){ lines.push_back(l); l.clear(); } else l.push_back(c);} if(!l.empty()) lines.push_back(l); auto g = (!lines.empty() && lines[0].find("RLE=1")!=std::string::npos)? hypergrid::load_map_rle_from_lines(lines): hypergrid::load_map_from_lines(lines); (void)g.w; }
  } catch(...) {}
  return 0;
}
