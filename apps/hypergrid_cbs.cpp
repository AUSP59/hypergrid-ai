\
// SPDX-License-Identifier: Apache-2.0
#include <iostream>
#include <fstream>
#include <sstream>
#include <regex>
#include "hypergrid/map_io.hpp"
#include "hypergrid/pgm_io.hpp"
#include "hypergrid/cbs.hpp"
#include "hypergrid/geojson.hpp"
#include "hypergrid/version.hpp"

using namespace hypergrid;

struct AgentIO { Hex s; Hex g; };
#include <chrono>
int main(int argc, char** argv){
  auto __t0 = std::chrono::high_resolution_clock::now(); // __PROFILE_START__
  if (argc < 3){
    std::cerr << "Usage: hypergrid-cbs <map> <agents.json> [--time0 T0] [--allow-wait] [--max-nodes N] [--json] [--geojson out.geojson]\\n";
    return 2;
  }
  std::string mapfile=argv[1], agentsfile=argv[2];
  int t0=0; bool allow_wait=false; int max_nodes=10000; bool as_json=false; std::optional<std::string> gjout; std::string objective="soc"; bool hold_goals=false; std::string cbs_heuristic="card"; bool use_lb=true; double ecbs_w=1.0; int jobs=0;
  for (int i=3;i<argc;i++){ std::string a=argv[i]; auto next=[&](int& i){ return std::string(argv[++i]); };
    if (a=="--time0") t0 = std::stoi(next(i));
    else if (a=="--allow-wait") allow_wait=true;
    else if (a=="--max-nodes") max_nodes = std::stoi(next(i));
    else if (a=="--json") as_json = true;
    else if (a=="--objective") objective = next(i);
    else if (a=="--hold-goals") hold_goals = true;
    else if (a=="--cbs-heuristic") cbs_heuristic = next(i);
    else if (a=="--no-lb") use_lb = false;
    else if (a=="--ecbs") ecbs_w = std::stod(next(i));
    else if (a=="--geojson") gjout = next(i);
    else if (a=="--jobs") jobs = std::stoi(next(i));
  }

  std::ifstream mf(mapfile, std::ios::binary);
  if (!mf){ std::cerr << "cannot open map\\n"; return 2; }
  std::istreambuf_iterator<char> it(mf.rdbuf()); std::string content(it, {});
  std::vector<unsigned char> blob; std::vector<std::string> lines;
  if (content.size()>=4 && content[0]=='H'&&content[1]=='G'&&content[2]=='M'&&content[3]=='1'){ blob.assign(content.begin(), content.end()); }
  else if (content.size()>=2 && content[0]=='P' && (content[1]=='2'||content[1]=='5')){ std::vector<unsigned char> b(content.begin(), content.end()); auto img = parse_pgm(b); auto vb = save_map_bin(grid_from_pgm(img,10)); blob = vb; }
  else { std::istringstream iss(content); std::string l; while (std::getline(iss,l)) lines.push_back(l); }
  Grid g = !blob.empty()? load_map_bin(blob) : ((lines.size()>0 && lines[0].find("RLE=1")!=std::string::npos) ? load_map_rle_from_lines(lines) : load_map_from_lines(lines));

  // Parse agents
  std::ifstream af(agentsfile); if (!af){ std::cerr << "cannot open agents.json\\n"; return 2; }
  std::string js((std::istreambuf_iterator<char>(af)), {});
  std::vector<Agent> agents;
  std::regex re("\\{\\s*\\\"start\\\"\\s*:\\s*\\{\\s*\\\"q\\\"\\s*:\\s*([-0-9]+)\\s*,\\s*\\\"r\\\"\\s*:\\s*([-0-9]+)\\s*\\}\\s*,\\s*\\\"goal\\\"\\s*:\\s*\\{\\s*\\\"q\\\"\\s*:\\s*([-0-9]+)\\s*,\\s*\\\"r\\\"\\s*:\\s*([-0-9]+)\\s*\\}\\s*\\}");
  for (auto it=std::sregex_iterator(js.begin(), js.end(), re); it!=std::sregex_iterator(); ++it){
    int sq=std::stoi((*it)[1]); int sr=std::stoi((*it)[2]);
    int gq=std::stoi((*it)[3]); int gr=std::stoi((*it)[4]);
    agents.push_back(Agent{Hex{sq,sr}, Hex{gq,gr}});
  }
  if (agents.empty()){ std::cerr<<"no agents found\\n"; return 2; }

  auto obj = (objective=="makespan"? CBSObjective::Makespan : CBSObjective::SumOfCosts);
  CBSHeuristic heu = (cbs_heuristic=="first"? CBSHeuristic::FirstConflict : (cbs_heuristic=="maxdelta"? CBSHeuristic::MaxDelta : CBSHeuristic::CardinalityFirst));
  auto res = cbs_solve(g, agents, t0, allow_wait, obj, heu, use_lb, max_nodes, (unsigned)jobs);
  if (hold_goals && res.found) extend_to_makespan(res.paths, t0);
  if (!res.found){
    if (as_json){ std::cout << "{\"version\":\""<<HYPERGRID_VERSION_STRING<<"\",\"found\":false,\"nodes\":"<<res.nodes_expanded<<"}\\n"; }
    else { std::cout << "no solution, nodes="<<res.nodes_expanded<<"\\n"; }
    return 1;
  }

  if (gjout){
    std::ofstream gj(*gjout);
    gj << "{\"type\":\"FeatureCollection\",\"features\":[";
    bool first=true;
    for (size_t i=0;i<res.paths.size();++i){
      if (!first) gj << ","; first=false;
      gj << "{\"type\":\"Feature\",\"properties\":{\"agent\":"<<i<<",\"cost\":"<<res.paths[i].cost<<"},\"geometry\":{\"type\":\"LineString\",\"coordinates\":[";
      for (size_t k=0;k<res.paths[i].steps.size();++k){ auto xy = axial_to_xy(res.paths[i].steps[k].h); gj << "["<<xy.first<<","<<xy.second<<"]"; if (k+1<res.paths[i].steps.size()) gj << ","; }
      gj << "]}}";
    }
    gj << "]}";
  }

  if (as_json){
    std::cout << "{\"version\":\""<<HYPERGRID_VERSION_STRING<<"\",\"found\":true,\"nodes\":"<<res.nodes_expanded<<",\"cost\":"<<res.cost<<",\"paths\":[";
    for (size_t i=0;i<res.paths.size();++i){
      auto &tp = res.paths[i];
      std::cout << "{\"cost\":"<<tp.cost<<",\"steps\":[";
      for (size_t k=0;k<tp.steps.size();++k){ auto st = tp.steps[k]; std::cout << "{\"q\":"<<st.h.q<<",\"r\":"<<st.h.r<<",\"t\":"<<st.t<<"}"; if(k+1<tp.steps.size()) std::cout<<","; }
      std::cout << "]}"; if (i+1<res.paths.size()) std::cout<<",";
    }
    std::cout << "]}\\n";
  } else {
    std::cout << "OK cost="<<res.cost<<" agents="<<res.paths.size()<<" nodes="<<res.nodes_expanded<<"\\n";
  }
  return 0;
}

// __PROFILE_END__
  auto __t1 = std::chrono::high_resolution_clock::now();
  auto __ms = std::chrono::duration_cast<std::chrono::milliseconds>(__t1-__t0).count();
  (void)__ms; /* available for future logging */
