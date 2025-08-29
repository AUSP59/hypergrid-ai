\
// SPDX-License-Identifier: Apache-2.0
#include "hypergrid/capi.h"
#include "hypergrid/map_io.hpp"
#include "hypergrid/pgm_io.hpp"
#include "hypergrid/astar.hpp"
#include <vector>
#include <string>
#include <fstream>
#include <sstream>
#include <cstdlib>

extern "C" int hg_astar_shortest(const char* map_path, hg_hex start, hg_hex goal, hg_path* out){
  if (!map_path || !out) return -1;
  using namespace hypergrid;
  std::ifstream mf(map_path, std::ios::binary);
  if (!mf) return -2;
  std::istreambuf_iterator<char> it(mf.rdbuf()); std::string content(it, {});
  std::vector<unsigned char> blob; std::vector<std::string> lines;
  if (content.size()>=4 && content[0]=='H'&&content[1]=='G'&&content[2]=='M'&&content[3]=='1'){ blob.assign(content.begin(), content.end()); }
  else if (content.size()>=2 && content[0]=='P' && (content[1]=='2'||content[1]=='5')){ std::vector<unsigned char> b(content.begin(), content.end()); auto img = parse_pgm(b); auto vb = save_map_bin(grid_from_pgm(img,10)); blob = vb; }
  else { std::istringstream iss(content); std::string l; while (std::getline(iss,l)) lines.push_back(l); }
  Grid g = !blob.empty()? load_map_bin(blob) : ((lines.size()>0 && lines[0].find("RLE=1")!=std::string::npos) ? load_map_rle_from_lines(lines) : load_map_from_lines(lines));
  auto pr = astar(g, Hex{start.q,start.r}, Hex{goal.q,goal.r});
  out->cost = pr.cost; out->found = pr.found?1:0; out->length = (int)pr.path.size();
  if (pr.path.empty()){ out->steps=nullptr; return 0; }
  out->steps = (hg_hex*)std::malloc(sizeof(hg_hex)*pr.path.size());
  if (!out->steps) return -3;
  for (size_t i=0;i<pr.path.size();++i){ out->steps[i] = hg_hex{pr.path[i].q, pr.path[i].r}; }
  return 0;
}
