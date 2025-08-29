\
// SPDX-License-Identifier: Apache-2.0
#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <regex>
#include <string>
#include "hypergrid/map_io.hpp"
#include "hypergrid/pgm_io.hpp"

using namespace hypergrid;

int main(int argc, char** argv){
  if (argc<4){
    std::cerr<<"Usage: hypergrid-render <map.(txt|pgm|bin)> <solution.json> <out.pgm>\\n";
    return 2;
  }
  // Load map
  std::ifstream mf(argv[1], std::ios::binary); if(!mf){ std::cerr<<"cannot open map\\n"; return 2; }
  std::string content((std::istreambuf_iterator<char>(mf)), {});
  Grid g;
  if (content.size()>=4 && content[0]=='H'&&content[1]=='G'&&content[2]=='M'&&content[3]=='1'){ std::vector<unsigned char> b(content.begin(), content.end()); g = load_map_bin(b); }
  else if (content.size()>=2 && content[0]=='P' && (content[1]=='2'||content[1]=='5')){ std::vector<unsigned char> b(content.begin(), content.end()); auto img=parse_pgm(b); g = grid_from_pgm(img,10); }
  else { std::istringstream iss(content); std::vector<std::string> lines; std::string l; while(std::getline(iss,l)) lines.push_back(l); g = (!lines.empty() && lines[0].find("RLE=1")!=std::string::npos)? load_map_rle_from_lines(lines): load_map_from_lines(lines); }

  // Parse JSON steps: {"paths":[{"steps":[{"q":..,"r":..}, ...]}, ...]}
  std::ifstream sf(argv[2]); if(!sf){ std::cerr<<"cannot open solution\\n"; return 2; }
  std::string js((std::istreambuf_iterator<char>(sf)), {});
  std::regex step_re("\\{\\s*\\\"q\\\"\\s*:\\s*([-0-9]+)\\s*,\\s*\\\"r\\\"\\s*:\\s*([-0-9]+)");
  std::vector<Hex> marks;
  for (auto it=std::sregex_iterator(js.begin(), js.end(), step_re); it!=std::sregex_iterator(); ++it){
    int q = std::stoi((*it)[1]); int r = std::stoi((*it)[2]); marks.push_back(Hex{q,r});
  }

  // Render to a gray image and draw marked cells in black
  Image img = pgm_from_grid(g);
  for (auto h: marks){
    if (!g.contains(h)) continue;
    auto p = grid_to_pixel(g, h);
    // draw a small cross centered at (p.x,p.y)
    for (int dy=-1; dy<=1; ++dy){
      for (int dx=-1; dx<=1; ++dx){
        int x = p.x + dx, y = p.y + dy;
        if (x>=0 && y>=0 && x<img.w && y<img.h) img.data[y*img.w + x] = 0;
      }
    }
  }
  std::vector<unsigned char> out = save_pgm(img);
  std::ofstream of(argv[3], std::ios::binary);
  of.write((const char*)out.data(), out.size());
  std::cerr<<"wrote "<<argv[3]<<" ("<<out.size()<<" bytes)\\n";
  return 0;
}
