\
// SPDX-License-Identifier: Apache-2.0
#include <chrono>
#include <iostream>
#include <fstream>
#include <sstream>
#include "hypergrid/map_io.hpp"
#include "hypergrid/td_astar.hpp"
#include "hypergrid/cbs.hpp"

using namespace hypergrid;
int main(int argc, char** argv){
  if (argc<3){ std::cerr<<"Usage: bench-runner <map> <agents.json>\n"; return 2; }
  // load map
  std::ifstream mf(argv[1]); std::string content((std::istreambuf_iterator<char>(mf)), {});
  Grid g; { std::istringstream iss(content); std::vector<std::string> lines; std::string l; while(std::getline(iss,l)) lines.push_back(l); g = (!lines.empty() && lines[0].find("RLE=1")!=std::string::npos)? load_map_rle_from_lines(lines): load_map_from_lines(lines); }
  // parse agents (basic)
  std::ifstream af(argv[2]); std::string js((std::istreambuf_iterator<char>(af)), {});
  std::vector<Agent> A; size_t pos=0; while(true){ auto s = js.find("\"start\"", pos); if (s==std::string::npos) break; auto q1 = js.find("\"q\"", s); auto c1=js.find(":", q1); auto comma1=js.find(",", c1); int sq=std::atoi(js.substr(c1+1, comma1-c1-1).c_str()); auto r1=js.find("\"r\"", comma1); auto c2=js.find(":", r1); auto close1=js.find("}", c2); int sr=std::atoi(js.substr(c2+1, close1-c2-1).c_str()); auto g1=js.find("\"goal\"", close1); auto q2=js.find("\"q\"", g1); auto cq2=js.find(":", q2); auto comma2=js.find(",", cq2); int gq=std::atoi(js.substr(cq2+1, comma2-cq2-1).c_str()); auto r2=js.find("\"r\"", comma2); auto cr2=js.find(":", r2); auto close2=js.find("}", cr2); int gr=std::atoi(js.substr(cr2+1, close2-cr2-1).c_str()); A.push_back(Agent{Hex{sq,sr}, Hex{gq,gr}}); pos=close2; }
  // time CBS
  auto t0 = std::chrono::steady_clock::now();
  auto R = cbs_solve(g, A, 0, true, CBSObjective::SumOfCosts, CBSHeuristic::CardinalityFirst, true, 10000);
  auto t1 = std::chrono::steady_clock::now();
  std::cout<<"found="<<R.found<<" nodes="<<R.nodes_expanded<<" cost="<<R.cost<<" ms="<<std::chrono::duration_cast<std::chrono::milliseconds>(t1-t0).count()<<"\n";
  return 0;
}
