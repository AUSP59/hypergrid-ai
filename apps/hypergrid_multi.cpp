// SPDX-License-Identifier: Apache-2.0
#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <unordered_set>
#include <tuple>
#include "hypergrid/map_io.hpp"
#include "hypergrid/pgm_io.hpp"
#include "hypergrid/td_astar.hpp"
#include "hypergrid/geojson.hpp"
#include "hypergrid/version.hpp"

using namespace hypergrid;

struct Agent { Hex s; Hex t; };

static std::string esc(const std::string& s){ std::string o; for(char c: s){ if(c=='"') o += "\\""; else o+=c; } return o; }

int main(int argc, char** argv){
  if (argc < 3){
    std::cerr << "Usage: hypergrid-multi <map> <agents.json> [--period P] [--time0 T0] [--allow-wait] [--geojson out.geojson] [--json]\n";
    return 2;
  }
  std::string mapfile = argv[1], agentsfile = argv[2];
  int period = 1000000; int time0 = 0; bool allow_wait=false; bool as_json=false; std::string geojson;
  for (int i=3;i<argc;i++){ std::string a=argv[i]; auto next=[&](int& i){ return std::string(argv[++i]); };
    if (a=="--period") period = std::stoi(next(i));
    else if (a=="--time0") time0 = std::stoi(next(i));
    else if (a=="--allow-wait") allow_wait = true;
    else if (a=="--json") as_json = true;
    else if (a=="--geojson") geojson = next(i);
  }

  std::ifstream mf(mapfile, std::ios::binary);
  if (!mf){ std::cerr << "cannot open map\n"; return 2; }
  std::istreambuf_iterator<char> it(mf.rdbuf()); std::string content(it, {});
  std::vector<unsigned char> blob; std::vector<std::string> lines;
  if (content.size()>=4 && content[0]=='H'&&content[1]=='G'&&content[2]=='M'&&content[3]=='1'){ blob.assign(content.begin(), content.end()); }
  else if (content.size()>=2 && content[0]=='P' && (content[1]=='2'||content[1]=='5')){ std::vector<unsigned char> b(content.begin(), content.end()); auto img = parse_pgm(b); auto vb = save_map_bin(grid_from_pgm(img,10)); blob = vb; }
  else { std::istringstream iss(content); std::string l; while (std::getline(iss,l)) lines.push_back(l); }
  Grid g = !blob.empty()? load_map_bin(blob) : ((lines.size()>0 && lines[0].find("RLE=1")!=std::string::npos) ? load_map_rle_from_lines(lines) : load_map_from_lines(lines));

  // Parse agents.json minimal (no external deps): {"agents":[{"start":{"q":..,"r":..},"goal":{"q":..,"r":..}},...]}
  std::ifstream af(agentsfile); if(!af){ std::cerr<<"cannot open agents.json\n"; return 2; }
  std::string aj((std::istreambuf_iterator<char>(af)), {});

  std::vector<Agent> agents;
  std::regex re_agent("\{\\s*\"start\"\s*:\s*\{\s*\"q\"\s*:\s*([-0-9]+)\s*,\s*\"r\"\s*:\s*([-0-9]+)\s*\}\s*,\s*\"goal\"\s*:\s*\{\s*\"q\"\s*:\s*([-0-9]+)\s*,\s*\"r\"\s*:\s*([-0-9]+)\s*\}\s*\}");
  for (auto it=std::sregex_iterator(aj.begin(), aj.end(), re_agent); it!=std::sregex_iterator(); ++it){
    int sq=std::stoi((*it)[1]); int sr=std::stoi((*it)[2]);
    int gq=std::stoi((*it)[3]); int gr=std::stoi((*it)[4]);
    agents.push_back(Agent{Hex{sq,sr}, Hex{gq,gr}});
  }
  if (agents.empty()){ std::cerr<<"no agents found\n"; return 2; }

  // Reservation table: set of (q,r,t) occupied times
  struct Key { int q; int r; int t; };
  struct KeyHash { size_t operator()(Key const& k) const noexcept { return std::hash<long long>{}(((long long)k.q<<40) ^ ((long long)k.r<<20) ^ (long long)k.t); } };
  struct KeyEq { bool operator()(Key const& a, Key const& b) const noexcept { return a.q==b.q && a.r==b.r && a.t==b.t; } };
  std::unordered_set<Key,KeyHash,KeyEq> occ;

  auto schedule = [&](Hex h, int tmod)->int{
    int t = tmod; // we set period large so tmod==absolute
    Key k{h.q,h.r,t};
    if (occ.find(k) != occ.end()) return 1000000; // effectively forbidden
    return 0;
  };

  std::vector<PathResult> results; results.reserve(agents.size());
  int now = time0;
  for (size_t i=0;i<agents.size();++i){
    auto A = agents[i];
    auto td = td_astar(g, A.s, A.t, period, now, schedule, /*allow_wait=*/true);
    auto pr = td.base;
    if (!pr.found){
      if (as_json){ std::cout << "{"version":""<<HYPERGRID_VERSION_STRING<<"","found":false,"agent":"<<i<<"}\n"; }
      else { std::cout << "agent "<<i<<" failed\n"; }
      return 1;
    }
    // Reserve occupancy times along the path
    int t = now;
    if (!pr.path.empty()){
      // reserve start at time t
      occ.insert(Key{pr.path.front().q, pr.path.front().r, t});
      for (size_t k=1;k<pr.path.size();++k){
        Hex n = pr.path[k];
        int step = g.at(n).terrain_cost;
        t += step;
        occ.insert(Key{n.q,n.r,t});
      }
    }
    now = t; // next agent starts after previous end by default (simple policy)
    results.push_back(pr);
  }

  if (as_json){
    std::cout << "{"version":""<<HYPERGRID_VERSION_STRING<<"","found":true,"agents":"<<results.size()<<","paths":[";
    for (size_t i=0;i<results.size();++i){
      auto &pr = results[i];
      std::cout << "{"cost":"<<pr.cost<<","path":[";
      for (size_t j=0;j<pr.path.size();++j){ auto h=pr.path[j]; std::cout << "{"q":"<<h.q<<","r":"<<h.r<<"}"; if(j+1<pr.path.size()) std::cout<<","; }
      std::cout << "]}"; if (i+1<results.size()) std::cout<<",";
    }
    std::cout << "]}\n";
  } else {
    for (size_t i=0;i<results.size();++i){ std::cout << "agent "<<i<<" cost="<<results[i].cost<<"\n"; }
  }

  if (!geojson.empty()){
    // Merge all paths into a single FC with index
    std::ofstream gj(geojson);
    gj << "{"type":"FeatureCollection","features":[";
    for (size_t i=0;i<results.size();++i){
      auto js = geojson_line(results[i].path);
      // inject index
      if (js.size()>0 && js[0]=='{'){
        gj << "{"type":"Feature","geometry": "<< (std::string)("{"type":"LineString","coordinates":") ; // placeholder
      }
    }
    // simpler: write one by one
    bool first=true;
    gj.seekp(0); // overwrite simple writer
    gj << "{"type":"FeatureCollection","features":[";
    for (size_t i=0;i<results.size();++i){
      auto &path = results[i].path;
      if (!first) gj << ","; first=false;
      gj << "{"type":"Feature","properties":{"agent":"<<i<<"},"geometry":{"type":"LineString","coordinates":[";
      for (size_t j=0;j<path.size();++j){ auto xy = axial_to_xy(path[j]); gj << "["<<xy.first<<","<<xy.second<<"]"; if (j+1<path.size()) gj<<","; }
      gj << "]}}";
    }
    gj << "]}";
  }

  return 0;
}
