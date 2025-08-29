// SPDX-License-Identifier: Apache-2.0
#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include "hypergrid/map_io.hpp"
#include "hypergrid/pgm_io.hpp"
#include "hypergrid/astar.hpp"
#include "hypergrid/astar_custom.hpp"
#include "hypergrid/alt.hpp"
#include "hypergrid/bfs.hpp"
#include "hypergrid/rbfs.hpp"

using namespace hypergrid;

int main(int argc, char** argv){
  if (argc < 2){ std::cerr << "Usage: hypergrid-scenario scenarios.csv\n"; return 2; }
  std::ifstream in(argv[1]); if (!in){ std::cerr << "cannot open file\n"; return 2; }
  std::string header; std::getline(in, header);
  std::cout << "row,algo,cost,found\n";
  std::string line; int row=0;
  while (std::getline(in, line)){
    ++row;
    if (line.empty()) continue;
    // CSV: map,start_q,start_r,goal_q,goal_r,algo(optional)
    std::istringstream ss(line);
    std::string map; std::getline(ss, map, ',');
    std::string s_q, s_r, g_q, g_r, algo; std::getline(ss, s_q, ','); std::getline(ss, s_r, ','); std::getline(ss, g_q, ','); std::getline(ss, g_r, ','); std::getline(ss, algo, ',');
    if (algo.empty()) algo = "astar";
    std::ifstream mf(map, std::ios::binary);
    std::istreambuf_iterator<char> it(mf.rdbuf());
    std::string content(it, {});
    std::vector<unsigned char> blob;
    std::vector<std::string> lines;
    if (content.size()>=4 && content[0]=='H' && content[1]=='G' && content[2]=='M' && content[3]=='1'){ blob.assign(content.begin(), content.end()); }
    else if (content.size()>=2 && content[0]=='P' && (content[1]=='2'||content[1]=='5')){ std::vector<unsigned char> b(content.begin(), content.end()); auto img = parse_pgm(b); Grid g = grid_from_pgm(img, 10); auto vb = save_map_bin(g); blob = vb; }
    else { std::istringstream iss(content); std::string l; while (std::getline(iss, l)) lines.push_back(l); }
    Grid g = !blob.empty() ? load_map_bin(blob) : ((lines.size()>0 && lines[0].find("RLE=1")!=std::string::npos) ? load_map_rle_from_lines(lines) : load_map_from_lines(lines));
    Hex s{std::stoi(s_q), std::stoi(s_r)}, t{std::stoi(g_q), std::stoi(g_r)};
    PathResult r;
    if (algo=="astar"){ r = astar(g, s, t); }
    else if (algo=="bfs"){ r = bfs_unit_cost(g, s, t); }
    else if (algo=="rbfs"){ r = rbfs_search(g, s, t).res; }
    else if (algo=="alt"){ auto S=build_landmarks(g, 6); auto h=[&](Hex x){return S.h(x,t);}; r = astar_custom(g, s, t, h); }
    else { r = astar(g, s, t); }
    std::cout << row << "," << algo << "," << (r.found? r.cost : -1) << "," << (r.found? 1:0) << "\n";
  }
  return 0;
}
