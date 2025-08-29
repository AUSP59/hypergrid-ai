\
// SPDX-License-Identifier: Apache-2.0
#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <string>
#include "hypergrid/map_io.hpp"
#include "hypergrid/pgm_io.hpp"
using namespace hypergrid;

static std::string slurp(const std::string& p){
  std::ifstream f(p, std::ios::binary);
  if(!f) throw std::runtime_error("cannot open "+p);
  return std::string((std::istreambuf_iterator<char>(f)), {});
}

int main(int argc, char** argv){
  if (argc<3){
    std::cerr<<"Usage: hypergrid-convert <in.(txt|pgm|bin)> <out.(txt|pgm|bin)>\\n";
    return 2;
  }
  std::string in = argv[1], out = argv[2];
  std::string content = slurp(in);
  Grid g;
  if (content.size()>=4 && content[0]=='H'&&content[1]=='G'&&content[2]=='M'&&content[3]=='1'){ std::vector<unsigned char> b(content.begin(), content.end()); g = load_map_bin(b); }
  else if (content.size()>=2 && content[0]=='P' && (content[1]=='2'||content[1]=='5')){ std::vector<unsigned char> b(content.begin(), content.end()); auto img=parse_pgm(b); g = grid_from_pgm(img,10); }
  else { std::istringstream iss(content); std::vector<std::string> lines; std::string l; while(std::getline(iss,l)) lines.push_back(l); g = (!lines.empty() && lines[0].find("RLE=1")!=std::string::npos)? load_map_rle_from_lines(lines): load_map_from_lines(lines); }

  std::ofstream of(out, std::ios::binary);
  if (!of){ std::cerr<<"cannot open out\n"; return 2; }
  if (out.size()>=4 && out.substr(out.size()-4)==".bin"){ auto b = save_map_bin(g); of.write((const char*)b.data(), b.size()); }
  else if (out.size()>=4 && out.substr(out.size()-4)==".pgm"){ auto img = pgm_from_grid(g); auto b = save_pgm(img); of.write((const char*)b.data(), b.size()); }
  else { auto lines = save_map_to_lines(g); for (auto &l: lines){ of<<l<<"\n"; } }
  std::cerr<<"converted "<<in<<" -> "<<out<<"\n";
  return 0;
}
