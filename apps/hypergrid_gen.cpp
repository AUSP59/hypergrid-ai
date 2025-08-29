// SPDX-License-Identifier: Apache-2.0
#include <iostream>
#include <random>
#include <fstream>
#include "hypergrid/hex.hpp"
#include "hypergrid/map_io.hpp"
#include "hypergrid/pgm_io.hpp"

using namespace hypergrid;
int main(int argc, char** argv){
  int R=20, max_cost=5, seed=1; double obstacle=0.15; std::string fmt="text"; std::string out="map.txt";
  for (int i=1;i<argc;i++){ std::string a=argv[i]; auto nxt=[&](int&i){return std::string(argv[++i]);};
    if (a=="--radius") R=std::stoi(nxt(i));
    else if (a=="--obstacle") obstacle=std::stod(nxt(i));
    else if (a=="--max-cost") max_cost=std::stoi(nxt(i));
    else if (a=="--seed") seed=std::stoi(nxt(i));
    else if (a=="--format") fmt=nxt(i);
    else if (a=="--out") out=nxt(i);
  }
  auto g = make_uniform_grid(R, 1);
  std::mt19937 rng(seed);
  std::uniform_real_distribution<double> U(0.0, 1.0);
  std::uniform_int_distribution<int> C(1, std::max(1,max_cost));
  for (int r=-R;r<=R;++r) for (int q=-R;q<=R;++q){
    Hex h{q,r}; if (!g.contains(h)) continue;
    auto &c = g.at(h);
    double u = U(rng);
    if (u < obstacle){ c.blocked=true; c.terrain_cost=1; }
    else { c.blocked=false; c.terrain_cost=C(rng); }
  }
  if (fmt=="text"){ std::ofstream f(out); f << save_map_text(g); }
  else if (fmt=="rle"){ std::ofstream f(out); f << save_map_rle(g); }
  else if (fmt=="json"){ std::ofstream f(out); f << save_map_json(g); }
  else if (fmt=="bin"){ auto v = save_map_bin(g); std::ofstream f(out, std::ios::binary); f.write((const char*)v.data(), (std::streamsize)v.size()); }
  else if (fmt=="pgm"){ auto v = pgm_from_grid(g); std::ofstream f(out, std::ios::binary); f.write((const char*)v.data(), (std::streamsize)v.size()); }
  else { std::cerr << "unknown format\n"; return 2; }
  return 0;
}
