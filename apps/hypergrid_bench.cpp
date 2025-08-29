\
// SPDX-License-Identifier: Apache-2.0
#include <iostream>
#include <fstream>
#include <chrono>
#include <sstream>
#include "hypergrid/map_io.hpp"
#include "hypergrid/pgm_io.hpp"
#include "hypergrid/astar.hpp"
#include "hypergrid/td_astar.hpp"

using namespace hypergrid;

int main(int argc, char** argv){
  if (argc < 2){
    std::cerr << "Usage: hypergrid-bench <scenarios.csv>\\n";
    return 2;
  }
  std::ifstream f(argv[1]); if(!f){ std::cerr<<"cannot open scenarios\\n"; return 2; }
  std::cout << "algo,map,start,goal,cost,ms\\n";
  std::string line; std::getline(f,line); // header optional
  while (std::getline(f,line)){
    if (line.empty()) continue;
    std::stringstream ss(line);
    std::string map, algo, sstr, gstr;
    std::getline(ss, map, ','); std::getline(ss, sstr, ','); std::getline(ss, gstr, ','); std::getline(ss, algo, ',');
    int sq, sr, gq, gr;
    sscanf(sstr.c_str(), "%d:%d", &sq, &sr);
    sscanf(gstr.c_str(), "%d:%d", &gq, &gr);
    std::ifstream mf(map, std::ios::binary); if(!mf){ continue; }
    std::istreambuf_iterator<char> it(mf.rdbuf()); std::string content(it, {});
    std::vector<unsigned char> blob; std::vector<std::string> lines;
    if (content.size()>=4 && content[0]=='H'&&content[1]=='G'&&content[2]=='M'&&content[3]=='1'){ blob.assign(content.begin(), content.end()); }
    else if (content.size()>=2 && content[0]=='P' && (content[1]=='2'||content[1]=='5')){ std::vector<unsigned char> b(content.begin(), content.end()); auto img = parse_pgm(b); auto vb = save_map_bin(grid_from_pgm(img,10)); blob = vb; }
    else { std::istringstream iss(content); std::string l; while (std::getline(iss,l)) lines.push_back(l); }
    Grid g = !blob.empty()? load_map_bin(blob) : ((lines.size()>0 && lines[0].find("RLE=1")!=std::string::npos) ? load_map_rle_from_lines(lines) : load_map_from_lines(lines));
    auto tic = std::chrono::high_resolution_clock::now();
    PathResult pr;
    if (algo=="astar") pr = astar(g, {sq,sr}, {gq,gr});
    else if (algo=="td") pr = td_astar(g, {sq,sr}, {gq,gr}, /*period*/1000000, /*t0*/0, [](Hex,int){return 0;}, false).base;
    else pr = astar(g,{sq,sr},{gq,gr});
    auto toc = std::chrono::high_resolution_clock::now();
    auto ms = std::chrono::duration_cast<std::chrono::milliseconds>(toc - tic).count();
    std::cout << algo << "," << map << "," << sstr << "," << gstr << "," << pr.cost << "," << ms << "\\n";
  }
  return 0;
}
