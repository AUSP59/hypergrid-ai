\
// SPDX-License-Identifier: Apache-2.0
#include <iostream>
#include <fstream>
#include <sstream>
#include <regex>
#include <vector>
#include <map>
#include <set>

struct Step { int q; int r; int t; };
int main(int argc, char** argv){
  if (argc<2){ std::cerr<<"Usage: hypergrid-sim <solution.json>\\n"; return 2; }
  std::ifstream f(argv[1]); if(!f){ std::cerr<<"cannot open\\n"; return 2; }
  std::string js((std::istreambuf_iterator<char>(f)), {});
  std::regex st("\\{\\s*\\\"q\\\"\\s*:\\s*([-0-9]+)\\s*,\\s*\\\"r\\\"\\s*:\\s*([-0-9]+)\\s*,\\s*\\\"t\\\"\\s*:\\s*([-0-9]+)\\s*\\}");
  std::vector<std::vector<Step>> paths(1);
  // naive: split by "steps" arrays
  size_t pos=0; int idx=-1;
  while(true){
    auto p = js.find("\"steps\"", pos);
    if (p==std::string::npos) break;
    idx++; if ((int)paths.size()<=idx) paths.resize(idx+1);
    auto o = js.find("[", p); auto c = js.find("]", o);
    std::string arr = js.substr(o, c-o+1);
    for (auto it=std::sregex_iterator(arr.begin(), arr.end(), st); it!=std::sregex_iterator(); ++it){
      paths[idx].push_back(Step{std::stoi((*it)[1]), std::stoi((*it)[2]), std::stoi((*it)[3])});
    }
    pos = c+1;
  }
  // simulate and detect collisions
  std::map<int, std::set<long long>> occ;
  auto key=[&](int q,int r)->long long{ return ((long long)q<<32) ^ (long long)r; };
  for (size_t i=0;i<paths.size();++i){
    for (auto s: paths[i]){
      auto& S = occ[s.t]; long long k = key(s.q,s.r);
      if (S.count(k)){ std::cout<<"COLLISION t="<<s.t<<" at ("<<s.q<<","<<s.r<<")\n"; }
      S.insert(k);
    }
  }
  std::cout<<"agents="<<paths.size()<<" T="<<(occ.empty()?0:occ.rbegin()->first)<<"\n";
  return 0;
}
