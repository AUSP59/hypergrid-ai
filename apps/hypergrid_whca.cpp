\
// SPDX-License-Identifier: Apache-2.0
#include <iostream>
#include <fstream>
#include <sstream>
#include <regex>
#include <unordered_set>
#include "hypergrid/map_io.hpp"
#include "hypergrid/pgm_io.hpp"
#include "hypergrid/td_astar.hpp"
#include "hypergrid/version.hpp"
using namespace hypergrid;

struct Agent { Hex s; Hex g; };

struct OccKey { int q; int r; int t; };
struct OccHash { size_t operator()(OccKey const& k) const noexcept { return std::hash<long long>{}(((long long)k.q<<40)^((long long)k.r<<20)^(long long)k.t); } };
struct OccEq { bool operator()(OccKey const& a, OccKey const& b) const noexcept { return a.q==b.q && a.r==b.r && a.t==b.t; } };

int main(int argc, char** argv){
  if (argc < 3){
    std::cerr << "Usage: hypergrid-whca <map> <agents.json> [--window W] [--lookahead L] [--json]\\n";
    return 2;
  }
  std::string mapfile=argv[1], agentsfile=argv[2];
  int W=5, L=20; bool as_json=false;
  for (int i=3;i<argc;i++){ std::string a=argv[i]; auto next=[&](int&i){ return std::string(argv[++i]); };
    if (a=="--window") W = std::stoi(next(i));
    else if (a=="--lookahead") L = std::stoi(next(i));
    else if (a=="--json") as_json=true;
  }
  // Load map
  std::ifstream mf(mapfile, std::ios::binary); if(!mf){ std::cerr<<"cannot open map\\n"; return 2; }
  std::istreambuf_iterator<char> it(mf.rdbuf()); std::string content(it, {});
  std::vector<unsigned char> blob; std::vector<std::string> lines;
  if (content.size()>=4 && content[0]=='H'&&content[1]=='G'&&content[2]=='M'&&content[3]=='1'){ blob.assign(content.begin(), content.end()); }
  else if (content.size()>=2 && content[0]=='P' && (content[1]=='2'||content[1]=='5')){ std::vector<unsigned char> b(content.begin(), content.end()); auto img = parse_pgm(b); auto vb = save_map_bin(grid_from_pgm(img,10)); blob = vb; }
  else { std::istringstream iss(content); std::string l; while (std::getline(iss,l)) lines.push_back(l); }
  Grid g = !blob.empty()? load_map_bin(blob) : ((lines.size()>0 && lines[0].find("RLE=1")!=std::string::npos) ? load_map_rle_from_lines(lines) : load_map_from_lines(lines));
  // Parse agents
  std::ifstream af(agentsfile); if(!af){ std::cerr<<"cannot open agents json\\n"; return 2; }
  std::string js((std::istreambuf_iterator<char>(af)), {});
  std::vector<Agent> A;
  std::regex re("\\{\\s*\\\"start\\\"\\s*:\\s*\\{\\s*\\\"q\\\"\\s*:\\s*([-0-9]+)\\s*,\\s*\\\"r\\\"\\s*:\\s*([-0-9]+)\\s*\\}\\s*,\\s*\\\"goal\\\"\\s*:\\s*\\{\\s*\\\"q\\\"\\s*:\\s*([-0-9]+)\\s*,\\s*\\\"r\\\"\\s*:\\s*([-0-9]+)\\s*\\}\\s*\\}");
  for (auto it2=std::sregex_iterator(js.begin(), js.end(), re); it2!=std::sregex_iterator(); ++it2){
    int sq=std::stoi((*it2)[1]); int sr=std::stoi((*it2)[2]);
    int gq=std::stoi((*it2)[3]); int gr=std::stoi((*it2)[4]);
    A.push_back(Agent{Hex{sq,sr}, Hex{gq,gr}});
  }
  if (A.empty()){ std::cerr<<"no agents\\n"; return 2; }

  std::unordered_set<OccKey,OccHash,OccEq> occ;
  auto schedule = [&](Hex h, int t)->int{
    OccKey k{h.q,h.r,t};
    return occ.count(k)? 1000000 : 0;
  };

  std::vector<std::vector<Hex>> paths(A.size());
  std::vector<int> progress(A.size(), 0);
  int global_t=0;
  bool all_done=false;

  while(!all_done){
    all_done=true;
    for (size_t i=0;i<A.size();++i){
      Hex cur = (progress[i] < (int)paths[i].size())? paths[i][progress[i]] : (progress[i]==0? A[i].s : paths[i].back());
      auto td = td_astar(g, cur, A[i].g, 100000000, global_t, schedule, true);
      if (!td.base.found) continue;
      std::vector<Hex> seg = td.base.path;
      int take = std::min((int)seg.size()-1, W);
      if (take < 0) take = 0;
      if (progress[i]==0 && paths[i].empty()){ paths[i].push_back(cur); }
      int t = global_t;
      for (int k=1;k<=take;k++){
        Hex n = seg[k];
        int step = g.at(n).terrain_cost; t += step;
        occ.insert(OccKey{n.q,n.r,t});
        paths[i].push_back(n);
      }
      progress[i] += take;
      if (!(paths[i].size()>0 && paths[i].back().q==A[i].g.q && paths[i].back().r==A[i].g.r)){
        all_done=false;
      }
    }
    global_t += W;
    if (global_t > 100000) break;
  }

  if (as_json){
    std::cout << "{\"version\":\""<<HYPERGRID_VERSION_STRING<<"\",\"found\":true,\"paths\":[";
    for (size_t i=0;i<paths.size();++i){
      std::cout << "{\"steps\":[";
      int t=0;
      for (size_t k=0;k<paths[i].size();++k){
        std::cout << "{\"q\":"<<paths[i][k].q<<",\"r\":"<<paths[i][k].r<<",\"t\":"<<t<<"}";
        if (k+1<paths[i].size()) std::cout << ",";
        if (k+1<paths[i].size()) t += g.at(paths[i][k+1]).terrain_cost;
      }
      std::cout << "]}"; if (i+1<paths.size()) std::cout << ",";
    }
    std::cout << "]}\\n";
  } else {
    for (size_t i=0;i<paths.size();++i) std::cout << "agent "<<i<<" steps="<<paths[i].size()<<"\n";
  }
  return 0;
}
