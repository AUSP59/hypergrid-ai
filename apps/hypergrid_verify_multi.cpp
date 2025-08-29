\
// SPDX-License-Identifier: Apache-2.0
#include <iostream>
#include <fstream>
#include <sstream>
#include <regex>
#include "hypergrid/map_io.hpp"
#include "hypergrid/pgm_io.hpp"
#include "hypergrid/verify_multi.hpp"

using namespace hypergrid;

int main(int argc, char** argv){
  if (argc < 3){
    std::cerr << "Usage: hypergrid-verify-multi <map> <solution.json> [--no-edge] [--json]\\n";
    return 2;
  }
  std::string mapfile=argv[1], solfile=argv[2];
  bool check_edge=true, as_json=false;
  for (int i=3;i<argc;i++){ std::string a=argv[i]; if (a=="--no-edge") check_edge=false; else if (a=="--json") as_json=true; }
  std::ifstream mf(mapfile, std::ios::binary);
  if (!mf){ std::cerr<<"cannot open map\\n"; return 2; }
  std::istreambuf_iterator<char> it(mf.rdbuf()); std::string content(it, {});
  std::vector<unsigned char> blob; std::vector<std::string> lines;
  if (content.size()>=4 && content[0]=='H'&&content[1]=='G'&&content[2]=='M'&&content[3]=='1'){ blob.assign(content.begin(), content.end()); }
  else if (content.size()>=2 && content[0]=='P' && (content[1]=='2'||content[1]=='5')){ std::vector<unsigned char> b(content.begin(), content.end()); auto img = parse_pgm(b); auto vb = save_map_bin(grid_from_pgm(img,10)); blob = vb; }
  else { std::istringstream iss(content); std::string l; while (std::getline(iss,l)) lines.push_back(l); }
  Grid g = !blob.empty()? load_map_bin(blob) : ((lines.size()>0 && lines[0].find("RLE=1")!=std::string::npos) ? load_map_rle_from_lines(lines) : load_map_from_lines(lines));

  // Minimal JSON parse: expect {"paths":[{"steps":[{"q":..,"r":..,"t":..}, ...]}, ...]}
  std::ifstream sf(solfile); if(!sf){ std::cerr<<"cannot open solution json\\n"; return 2; }
  std::string js((std::istreambuf_iterator<char>(sf)), {});

  std::vector<AgentSteps> P;
  // Find each agent block
  std::regex agent_re("\\{\\s*\\\"steps\\\"\\s*:\\s*\\[([^\\]]*)\\]");
  for (auto it=std::sregex_iterator(js.begin(), js.end(), agent_re); it!=std::sregex_iterator(); ++it){
    std::string block = (*it)[1];
    std::regex step_re("\\{\\s*\\\"q\\\"\\s*:\\s*([-0-9]+)\\s*,\\s*\\\"r\\\"\\s*:\\s*([-0-9]+)\\s*,\\s*\\\"t\\\"\\s*:\\s*([-0-9]+)\\s*\\}");
    AgentSteps A;
    for (auto sit=std::sregex_iterator(block.begin(), block.end(), step_re); sit!=std::sregex_iterator(); ++sit){
      int q=std::stoi((*sit)[1]); int r=std::stoi((*sit)[2]); int t=std::stoi((*sit)[3]);
      A.steps.push_back(StepIn{q,r,t});
    }
    if (!A.steps.empty()) P.push_back(A);
  }

  auto rep = verify_multi(g, P, check_edge);
  if (as_json){
    std::cout << "{\"ok\":"<<(rep.ok?"true":"false")<<",\"reason\":\""<<rep.reason<<"\",\"agents\":"<<rep.agents<<",\"makespan\":"<<rep.makespan<<"}\\n";
  } else {
    std::cout << (rep.ok? "OK":"FAIL") << ": " << rep.reason << " agents="<<rep.agents<<" makespan="<<rep.makespan<<"\\n";
  }
  return rep.ok? 0:1;
}
