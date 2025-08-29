// SPDX-License-Identifier: Apache-2.0
#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include "hypergrid/hex.hpp"
#include "hypergrid/map_io.hpp"
int main(int argc, char** argv){
  if (argc<2){ std::cerr << "usage: hypergrid-validate <mapfile>\n"; return 2; }
  std::ifstream in(argv[1]);
  if (!in){ std::cerr << "cannot open: "<<argv[1]<<"\n"; return 1; }
  std::vector<std::string> lines; std::string s; while (std::getline(in,s)) lines.push_back(s);
  hypergrid::Grid g = (lines.size()>0 && lines[0].find("RLE=1")!=std::string::npos)
    ? hypergrid::load_map_rle_from_lines(lines)
    : hypergrid::load_map_from_lines(lines);
  int blocked=0, open=0, maxc=0, minc=1e9;
  for (int r=-g.radius;r<=g.radius;++r) for (int q=-g.radius;q<=g.radius;++q){
    hypergrid::Hex h{q,r}; if (!g.contains(h)) continue;
    auto& c = g.at(h); if (c.blocked) blocked++; else open++;
    if (!c.blocked){ if (c.terrain_cost>maxc) maxc=c.terrain_cost; if (c.terrain_cost<minc) minc=c.terrain_cost; }
  }
  std::cout << "radius="<<g.radius<<" open="<<open<<" blocked="<<blocked<<" min_cost="<<minc<<" max_cost="<<maxc<<"\n";
  return 0;
}
