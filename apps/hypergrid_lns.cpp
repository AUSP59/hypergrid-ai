\
// SPDX-License-Identifier: Apache-2.0
#include <iostream>
#include <fstream>
#include <sstream>
#include <regex>
#include <unordered_set>
#include <random>
#include <chrono>
#include "hypergrid/map_io.hpp"
#include "hypergrid/pgm_io.hpp"
#include "hypergrid/td_astar.hpp"
#include "hypergrid/version.hpp"

using namespace hypergrid;
struct Agent { Hex s; Hex g; };

struct OccKey { int q; int r; int t; };
struct OccHash { size_t operator()(OccKey const& k) const noexcept { return std::hash<long long>{}(((long long)k.q<<40)^((long long)k.r<<20)^(long long)k.t); } };
struct OccEq { bool operator()(OccKey const& a, OccKey const& b) const noexcept { return a.q==b.q && a.r==b.r && a.t==b.t; } };

static Grid grid_from_any_text(const std::string& content){
  std::vector<unsigned char> blob;
  std::vector<std::string> lines;
  if (content.size()>=4 && content[0]=='H'&&content[1]=='G'&&content[2]=='M'&&content[3]=='1'){
    blob.assign(content.begin(), content.end());
    return load_map_bin(blob);
  } else if (content.size()>=2 && content[0]=='P' && (content[1]=='2'||content[1]=='5')){
    std::vector<unsigned char> b(content.begin(), content.end());
    auto img = parse_pgm(b); return grid_from_pgm(img,10);
  } else {
    std::istringstream iss(content); std::string l; while (std::getline(iss,l)) lines.push_back(l);
    if (!lines.empty() && lines[0].find("RLE=1")!=std::string::npos) return load_map_rle_from_lines(lines);
    return load_map_from_lines(lines);
  }
}

int main(int argc, char** argv){
  if (argc < 3){
    std::cerr << "Usage: hypergrid-lns <map> <agents.json> [--iters N] [--batch K] [--window W] [--json]\\n";
    return 2;
  }
  std::string mapfile=argv[1], agentsfile=argv[2];
  int iters=20, batch=3, window=8; bool as_json=false;
  for (int i=3;i<argc;i++){ std::string a=argv[i]; auto next=[&](int&i){ return std::string(argv[++i]); };
    if (a=="--iters") iters = std::stoi(next(i));
    else if (a=="--batch") batch = std::stoi(next(i));
    else if (a=="--window") window = std::stoi(next(i));
    else if (a=="--json") as_json=true;
  }

  // Load map
  std::ifstream mf(mapfile, std::ios::binary); if(!mf){ std::cerr<<"cannot open map\\n"; return 2; }
  std::istreambuf_iterator<char> it(mf.rdbuf()); std::string content(it, {});
  Grid g = grid_from_any_text(content);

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

  // Initial reservation-free plans (single-agent shortest)
  std::vector<std::vector<Hex>> best_paths(A.size());
  std::vector<int> best_cost(A.size(), 0);
  for (size_t i=0;i<A.size();++i){
    auto pr = astar(g, A[i].s, A[i].g);
    if (!pr.found){ std::cerr<<"agent "<<i<<" unreachable\n"; return 1; }
    best_paths[i] = pr.path; best_cost[i]=pr.cost;
  }

  auto total_cost = [&](){ long long s=0; for (auto c: best_cost) s+=c; return s; };

  // LNS loop: replan batches with reservations for others, WHCA-style within window
  std::mt19937_64 rng(1234567);
  std::uniform_int_distribution<int> dist(0, (int)A.size()-1);
  long long best_total = total_cost();
  for (int itn=0; itn<iters; ++itn){
    // pick batch agents (deterministic round-robin-ish)
    std::vector<int> pick; pick.reserve(batch);
    int seed = (int)((itn*9973ull) % A.size());
    for (int k=0;k<batch;k++){ pick.push_back((seed + k*3) % (int)A.size()); }

    // build reservation of non-picked agents up to an ample horizon using their current paths
    std::unordered_set<long long> occ;
    auto key=[&](int q,int r,int t)->long long{ return ((long long)q<<42)^((long long)r<<21)^(long long)t; };
    auto reserve_path=[&](const std::vector<Hex>& P){
      int t=0;
      for (size_t i=0;i+1<P.size();++i){ t += g.at(P[i+1]).terrain_cost; occ.insert(key(P[i+1].q,P[i+1].r,t)); }
    };
    for (size_t i=0;i<A.size();++i){
      if (std::find(pick.begin(), pick.end(), (int)i)==pick.end()) reserve_path(best_paths[i]);
    }

    auto schedule = [&](Hex h, int t)->int{
      return occ.count(key(h.q,h.r,t))? 1000000 : 0;
    };

    // replan batch sequentially with TD-A* within a sliding window horizon
    std::vector<std::vector<Hex>> new_paths = best_paths;
    std::vector<int> new_cost = best_cost;
    bool any_change=false;
    for (int id : pick){
      Hex s = new_paths[id].empty()? A[id].s : new_paths[id].front();
      auto td = td_astar(g, s, A[id].g, 100000000, /*t0*/0, schedule, /*wait*/true);
      if (!td.base.found) continue;
      // truncate to window if longer
      std::vector<Hex> p = td.base.path;
      if ((int)p.size()>window+1) p.resize(window+1);
      new_paths[id] = p;
      new_cost[id] = td.base.cost;
      reserve_path(p);
      any_change=true;
    }
    if (!any_change) continue;
    long long cand = 0; for (auto c: new_cost) cand += c;
    if (cand < best_total){
      best_total = cand; best_paths.swap(new_paths); best_cost.swap(new_cost);
    }
  }

  if (as_json){
    std::cout << "{\"version\":\""<<HYPERGRID_VERSION_STRING<<"\",\"found\":true,\"cost\":"<< best_total <<",\"paths\":[";
    for (size_t i=0;i<best_paths.size();++i){
      std::cout << "{\"steps\":[";
      int t=0;
      for (size_t k=0;k<best_paths[i].size();++k){
        std::cout << "{\"q\":"<<best_paths[i][k].q<<",\"r\":"<<best_paths[i][k].r<<",\"t\":"<<t<<"}";
        if (k+1<best_paths[i].size()) std::cout << ",";
        if (k+1<best_paths[i].size()) t += g.at(best_paths[i][k+1]).terrain_cost;
      }
      std::cout << "]}"; if (i+1<best_paths.size()) std::cout << ",";
    }
    std::cout << "]}\\n";
  } else {
    std::cout << "LNS total="<<best_total<<" agents="<<A.size()<<"\n";
  }
  return 0;
}
