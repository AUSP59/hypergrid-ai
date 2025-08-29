\
// SPDX-License-Identifier: Apache-2.0
#include <iostream>
#include <fstream>
#include <sstream>
#include <regex>
#include <map>
#include "hypergrid/map_io.hpp"
#include "hypergrid/pgm_io.hpp"
#include "hypergrid/sipp.hpp"
#include "hypergrid/version.hpp"

using namespace hypergrid;

int main(int argc, char** argv){
  if (argc < 3){
    std::cerr << "Usage: hypergrid-sipp <map> <intervals.json> [--start q,r] [--goal q,r] [--time0 T0] [--json]\\n";
    return 2;
  }
  std::string mapfile=argv[1], intfile=argv[2];
  Hex s{0,0}, t{0,0}; int t0=0; bool as_json=false;
  for (int i=3;i<argc;i++){ std::string a=argv[i]; auto next=[&](int&i){ return std::string(argv[++i]); };
    if (a=="--start"){ std::string v=next(i); auto c=v.find(","); s={std::stoi(v.substr(0,c)), std::stoi(v.substr(c+1))}; }
    else if (a=="--goal"){ std::string v=next(i); auto c=v.find(","); t={std::stoi(v.substr(0,c)), std::stoi(v.substr(c+1))}; }
    else if (a=="--time0") t0=std::stoi(next(i));
    else if (a=="--json") as_json=true;
  }
  std::ifstream mf(mapfile, std::ios::binary);
  if (!mf){ std::cerr << "cannot open map\\n"; return 2; }
  std::istreambuf_iterator<char> it(mf.rdbuf()); std::string content(it, {});
  std::vector<unsigned char> blob; std::vector<std::string> lines;
  if (content.size()>=4 && content[0]=='H'&&content[1]=='G'&&content[2]=='M'&&content[3]=='1'){ blob.assign(content.begin(), content.end()); }
  else if (content.size()>=2 && content[0]=='P' && (content[1]=='2'||content[1]=='5')){ std::vector<unsigned char> b(content.begin(), content.end()); auto img = parse_pgm(b); auto vb = save_map_bin(grid_from_pgm(img,10)); blob = vb; }
  else { std::istringstream iss(content); std::string l; while (std::getline(iss,l)) lines.push_back(l); }
  Grid g = !blob.empty()? load_map_bin(blob) : ((lines.size()>0 && lines[0].find("RLE=1")!=std::string::npos) ? load_map_rle_from_lines(lines) : load_map_from_lines(lines));

  // Parse intervals: {"cells":[{"q":..,"r":..,"intervals":[[a,b], [c,d], ...]}]}
  std::ifstream jf(intfile); if(!jf){ std::cerr<<"cannot open intervals.json\\n"; return 2; }
  std::string js((std::istreambuf_iterator<char>(jf)), {});
  std::map<Hex,SIPPCell,HexLess> cells;
  std::regex cell_re("\\{\\s*\\\"q\\\"\\s*:\\s*([-0-9]+)\\s*,\\s*\\\"r\\\"\\s*:\\s*([-0-9]+)\\s*,\\s*\\\"intervals\\\"\\s*:\\s*\\[([^\\]]*)\\]");
  for (auto it2=std::sregex_iterator(js.begin(), js.end(), cell_re); it2!=std::sregex_iterator(); ++it2){
    int q=std::stoi((*it2)[1]); int r=std::stoi((*it2)[2]); std::string arr=(*it2)[3];
    std::regex pair_re("\\[\\s*([-0-9]+)\\s*,\\s*([-0-9]+)\\s*\\]");
    SIPPCell c; for (auto pit=std::sregex_iterator(arr.begin(), arr.end(), pair_re); pit!=std::sregex_iterator(); ++pit){
      int a=std::stoi((*pit)[1]); int b=std::stoi((*pit)[2]);
      if (a>b) std::swap(a,b); c.safe.push_back(Interval{a,b});
    }
    // merge
    std::sort(c.safe.begin(), c.safe.end(), [](auto A, auto B){ return A.start<B.start || (A.start==B.start && A.end<B.end); });
    std::vector<Interval> m; for (auto iv: c.safe){ if (m.empty() || iv.start>m.back().end+1) m.push_back(iv); else m.back().end = std::max(m.back().end, iv.end); } c.safe=m;
    cells[Hex{q,r}] = c;
  }

  auto R = sipp_plan(g, s, t, t0, cells, /*allow_wait=*/true);
  if (as_json){
    if (!R.base.found){ std::cout << "{\"version\":\""<<HYPERGRID_VERSION_STRING<<"\",\"found\":false}\\n"; return 1; }
    std::cout << "{\"version\":\""<<HYPERGRID_VERSION_STRING<<"\",\"found\":true,\"cost\":"<<R.base.cost<<",\"time_end\":"<<R.time_end<<",\"path\":[";
    for (size_t i=0;i<R.base.path.size();++i){ auto h=R.base.path[i]; std::cout << "{\"q\":"<<h.q<<",\"r\":"<<h.r<<"}"; if(i+1<R.base.path.size()) std::cout<<","; }
    std::cout << "]}\\n";
  } else {
    std::cout << (R.base.found? "OK":"FAIL") << " cost="<<R.base.cost<<" tend="<<R.time_end<<"\\n";
  }
  return R.base.found?0:1;
}
