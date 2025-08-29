// SPDX-License-Identifier: Apache-2.0
#include <iostream>
#include <vector>
#include <queue>
#include <fstream>
#include "hypergrid/hex.hpp"
#include "hypergrid/pgm_io.hpp"
#include "hypergrid/map_io.hpp"

using namespace hypergrid;

int main(int argc, char** argv){
  if (argc < 3){ std::cerr << "Usage: hypergrid-sdf <map> <out.pgm>\n"; return 2; }
  std::ifstream mf(argv[1], std::ios::binary);
  std::istreambuf_iterator<char> it(mf.rdbuf()); std::string content(it, {});
  std::vector<unsigned char> blob; std::vector<std::string> lines;
  if (content.size()>=4 && content[0]=='H'&&content[1]=='G'&&content[2]=='M'&&content[3]=='1'){ blob.assign(content.begin(), content.end()); }
  else if (content.size()>=2 && content[0]=='P' && (content[1]=='2'||content[1]=='5')){ std::vector<unsigned char> b(content.begin(), content.end()); auto img = parse_pgm(b); auto vb = save_map_bin(grid_from_pgm(img,10)); blob = vb; }
  else { std::istringstream iss(content); std::string l; while (std::getline(iss,l)) lines.push_back(l); }
  Grid g = !blob.empty()? load_map_bin(blob) : ((lines.size()>0 && lines[0].find("RLE=1")!=std::string::npos) ? load_map_rle_from_lines(lines) : load_map_from_lines(lines));
  int R = g.radius; int N = 2*R + 1;
  std::vector<int> dist(N*N, 1e9);
  auto idx=[&](Hex h){ return (h.q+R)*N + (h.r+R); };
  std::queue<Hex> q;
  for (int r=-R;r<=R;++r) for (int x=-R;x<=R;++x){ Hex h{x,r}; if (!g.contains(h)) continue; if (g.at(h).blocked){ dist[idx(h)]=0; q.push(h);} }
  while(!q.empty()){
    Hex u=q.front(); q.pop();
    for (auto v: neighbors(u)){
      if (!g.contains(v)) continue;
      int iu=idx(u), iv=idx(v);
      if (dist[iv] > dist[iu] + 1){ dist[iv] = dist[iu]+1; q.push(v); }
    }
  }
  // Convert to PGM, higher = safer
  int maxd=1; for (auto d: dist) if (d<1e9 && d>maxd) maxd=d;
  std::ostringstream hdr; hdr << "P5\n"<<N<<" "<<N<<"\n255\n";
  std::vector<unsigned char> img; auto hs=hdr.str(); img.insert(img.end(), hs.begin(), hs.end());
  for (int r=-R;r<=R;++r) for (int x=-R;x<=R;++x){
    Hex h{x,r}; unsigned char val=0; if (g.contains(h)){ int d=dist[idx(h)]; if (d>=1e9) d=0; val = (unsigned char) ( (maxd? (d*255)/maxd : 0) ); }
    img.push_back(val);
  }
  std::ofstream out(argv[2], std::ios::binary); out.write((const char*)img.data(), (std::streamsize)img.size());
  return 0;
}
