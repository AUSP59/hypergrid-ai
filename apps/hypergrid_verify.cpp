\
// SPDX-License-Identifier: Apache-2.0
#include <fstream>
#include <iostream>
#include <sstream>
#include <vector>
#include <string>
#include "hypergrid/map_io.hpp"
#include "hypergrid/pgm_io.hpp"
#include "hypergrid/verify_multi.hpp"

using namespace hypergrid;

static std::string slurp(const std::string& p){
  std::ifstream f(p, std::ios::binary); if(!f) throw std::runtime_error("cannot open "+p);
  return std::string((std::istreambuf_iterator<char>(f)), {});
}

int main(int argc, char** argv){
  if (argc<3){
    std::cerr<<"Usage: hypergrid-verify <map.(txt|pgm|bin)> <solution.json>\\n"; return 2;
  }
  std::string mapc = slurp(argv[1]);
  Grid g;
  if (mapc.size()>=4 && mapc[0]=='H'&&mapc[1]=='G'&&mapc[2]=='M'&&mapc[3]=='1'){ std::vector<unsigned char> b(mapc.begin(), mapc.end()); g = load_map_bin(b); }
  else if (mapc.size()>=2 && mapc[0]=='P' && (mapc[1]=='2'||mapc[1]=='5')){ std::vector<unsigned char> b(mapc.begin(), mapc.end()); auto img=parse_pgm(b); g = grid_from_pgm(img,10); }
  else { std::istringstream iss(mapc); std::vector<std::string> lines; std::string l; while(std::getline(iss,l)) lines.push_back(l); g = (!lines.empty() && lines[0].find("RLE=1")!=std::string::npos)? load_map_rle_from_lines(lines): load_map_from_lines(lines); }
  std::string sol = slurp(argv[2]);
  auto V = verify_multi_json(g, sol);
  if (V.ok){ std::cout<<"OK"<<std::endl; return 0; }
  else { std::cout<<"FAIL errors="<<V.errors.size()<<std::endl; return 1; }
}
