// SPDX-License-Identifier: Apache-2.0
#pragma once
// Amalgamated single header for HyperGrid-AI

// ===== hex.hpp =====
// SPDX-License-Identifier: Apache-2.0

#include <array>
#include <cstddef>
#include <cstdint>
#include <vector>
#include <string>
#include <stdexcept>
#include <limits>
#include <sstream>
#include <optional>

namespace hypergrid {

struct Hex {
  // Axial hex (q,r)

  int q; // axial q
  int r; // axial r
  constexpr bool operator==(const Hex& other) const noexcept { return q == other.q && r == other.r; }
  constexpr bool operator!=(const Hex& other) const noexcept { return !(*this == other); }
};

[[nodiscard]] inline std::string to_string(const Hex& h) {
  return std::to_string(h.q) + "," + std::to_string(h.r);
}

[[nodiscard]] inline Hex parse_hex(const std::string& s) {
  auto comma = s.find(',');
  if (comma == std::string::npos) throw std::invalid_argument("hex must be q,r");
  int q = std::stoi(s.substr(0, comma));
  int r = std::stoi(s.substr(comma+1));
  return {q, r};
}

[[nodiscard]] inline int hex_distance(const Hex& a, const Hex& b) {
  // convert to cube coords: x=q, z=r, y=-x-z
  auto ax = a.q, az = a.r, ay = -ax - az;
  auto bx = b.q, bz = b.r, by = -bx - bz;
  int dx = ax - bx, dy = ay - by, dz = az - bz;
  auto abs = [](int v){ return v < 0 ? -v : v; };
  return (abs(dx) + abs(dy) + abs(dz)) / 2;
}

[[nodiscard]] inline std::array<Hex,6> neighbors(const Hex& h) {
  static constexpr std::array<Hex,6> dirs{{ {+1,0},{+1,-1},{0,-1},{-1,0},{-1,+1},{0,+1} }};
  std::array<Hex,6> out{};
  for (size_t i=0;i<6;i++) out[i] = {h.q + dirs[i].q, h.r + dirs[i].r};
  return out;
}

struct GridCell {
  int terrain_cost = 1; // >=1
  bool blocked = false;
};

struct Grid {
  int radius = 0; // inclusive axial radius (hexagonal map); 0 => only origin
  std::vector<GridCell> cells; // flattened storage

  bool contains(const Hex& h) const noexcept {
    return hex_distance({0,0}, h) <= radius;
  }

  size_t index_of(const Hex& h) const {
    if (!contains(h)) throw std::out_of_range("hex outside grid");
    // map (q,r) to index by enumerating rings; compute compact index:
    // total cells = 1 + 3*r*(r+1)
    int R = radius;
    // convert axial to offset index via hash: shift q by +R, r by +R, then scanline
    int width = 2*R+1;
    int qoff = h.q + R;
    int roff = h.r + R;
    // invalid hexes (outside diamond) are excluded by contains
    return static_cast<size_t>(roff * width + qoff);
  }

  const GridCell& at(const Hex& h) const { return cells[index_of(h)]; }
  GridCell& at(const Hex& h) { return cells[index_of(h)]; }
};

inline Grid make_uniform_grid(int radius, int terrain_cost=1) {
  if (radius < 0) throw std::invalid_argument("radius must be >=0");
  int width = 2*radius + 1;
  std::vector<GridCell> cells(static_cast<size_t>(width * width));
  for (int r=-radius; r<=radius; ++r) {
    for (int q=-radius; q<=radius; ++q) {
      Hex h{q,r};
      size_t idx = static_cast<size_t>((r+radius)*width + (q+radius));
      if (hex_distance({0,0}, h) <= radius) {
        cells[idx] = GridCell{terrain_cost,false};
      } else {
        cells[idx] = GridCell{999999,true}; // mark outside as blocked
      }
    }
  }
  return Grid{radius, std::move(cells)};
}

inline Grid load_map_from_lines(const std::vector<std::string>& lines) {
  // Format:
  // first line: R=<radius>
  // subsequent lines: q,r:cost:block; ...
  if (lines.empty()) throw std::invalid_argument("empty map");
  int radius = 0;
  {
    auto p = lines[0].find("R=");
    if (p == std::string::npos) throw std::invalid_argument("first line must be R=<int>");
    radius = std::stoi(lines[0].substr(p+2));
  }
  Grid g = make_uniform_grid(radius, 1);
  for (size_t i=1;i<lines.size();++i) {
    if (lines[i].empty()) continue;
    std::istringstream iss(lines[i]);
    std::string token;
    while (std::getline(iss, token, ' ')) {
      if (token.empty()) continue;
      auto c1 = token.find(':');
      auto c2 = token.find(':', c1+1);
      if (c1==std::string::npos || c2==std::string::npos) throw std::invalid_argument("bad cell token");
      Hex h = parse_hex(token.substr(0, c1));
      int cost = std::stoi(token.substr(c1+1, c2-c1-1));
      bool blocked = (token.substr(c2+1) == "block");
      if (!g.contains(h)) throw std::invalid_argument("cell outside grid");
      auto& cell = g.at(h);
      cell.terrain_cost = cost;
      cell.blocked = blocked;
    }
  }
  return g;
}

} // namespace hypergrid

// ===== astar.hpp =====
// SPDX-License-Identifier: Apache-2.0

#include "hex.hpp"
#include "metrics.hpp"
#include <queue>
#include <unordered_map>
#include <functional>

namespace hypergrid {

struct PathResult {
  std::vector<Hex> path;
  int cost = 0;
  bool found = false;
};

inline size_t hex_hash(const Hex& h) noexcept {
  return (static_cast<size_t>(h.q) << 32) ^ static_cast<size_t>(h.r);
}

struct HexHasher { size_t operator()(const Hex& h) const noexcept { return hex_hash(h); } };
struct HexEq { bool operator()(const Hex& a, const Hex& b) const noexcept { return a==b; } };

inline PathResult astar(const Grid& g, Hex start, Hex goal) {
  return astar_weighted(g, start, goal, 1.0, 0);
}

inline PathResult astar_weighted(const Grid& g, Hex start, Hex goal, double weight, size_t max_expansions) {
  if (!g.contains(start) || !g.contains(goal)) return {{},0,false};
  if (g.at(start).blocked || g.at(goal).blocked) return {{},0,false};

  struct Node { Hex h; int g; int f; };
  auto cmp = [](const Node& a, const Node& b){ return a.f > b.f; };
  std::priority_queue<Node, std::vector<Node>, decltype(cmp)> open(cmp);

  std::unordered_map<Hex, int, HexHasher, HexEq> gscore;
  std::unordered_map<Hex, Hex, HexHasher, HexEq> parent;
  auto hfun = [&](Hex x){ return hex_distance(x, goal); };

  gscore[start] = 0;
  int hf0 = static_cast<int>(weight * hfun(start));
  open.push({start,0,hf0});

  size_t expansions_on_pop = 0;

  while (!open.empty()) {
    if (max_expansions && expansions_on_pop >= max_expansions) return {{},0,false};
    Node cur = open.top(); open.pop();
    ++expansions_on_pop;

    if (cur.h == goal) {
      std::vector<Hex> path;
      Hex p = goal;
      int cost = gscore[goal];
      while (!(p == start)) { path.push_back(p); p = parent[p]; }
      path.push_back(start);
      std::reverse(path.begin(), path.end());
      return {path, cost, true};
    }
    for (const auto& n : neighbors(cur.h)) {
      if (!g.contains(n)) continue;
      const auto& cell = g.at(n);
      if (cell.blocked) continue;
      long cand = static_cast<long>(gscore[cur.h]) + cell.terrain_cost;
      if (cand < 0 || cand > std::numeric_limits<int>::max()) continue;
      int tentative = static_cast<int>(cand);
      auto it = gscore.find(n);
      if (it == gscore.end() || tentative < it->second) {
        gscore[n] = tentative;
        parent[n] = cur.h;
        int hf = static_cast<int>(weight * hfun(n));
        open.push({n, tentative, tentative + hf});
      }
    }
  }
  return {{},0,false};
}


// ===== astar_bidir.hpp =====
// SPDX-License-Identifier: Apache-2.0

#include "hex.hpp"
#include <queue>
#include <unordered_map>

namespace hypergrid {

struct BidirResult {
  std::vector<Hex> path;
  int cost = 0;
  bool found = false;
};

struct NodeKey { Hex h; bool from_start; };
struct HexHasher { size_t operator()(const Hex& h) const noexcept { return (size_t(h.q)<<32) ^ size_t(h.r); } };
struct HexEq { bool operator()(const Hex& a, const Hex& b) const noexcept { return a.q==b.q && a.r==b.r; } };

inline BidirResult astar_bidir(const Grid& g, Hex start, Hex goal) {
  if (!g.contains(start) || !g.contains(goal)) return {{},0,false};
  if (g.at(start).blocked || g.at(goal).blocked) return {{},0,false};
  auto hfun = [&](Hex x, Hex y){ return hex_distance(x, y); };

  struct Node { Hex h; int g; int f; bool dir; };
  auto cmp = [](const Node& a, const Node& b){ return a.f > b.f; };
  std::priority_queue<Node, std::vector<Node>, decltype(cmp)> open(cmp);

  std::unordered_map<Hex, int, HexHasher, HexEq> gS, gT;
  std::unordered_map<Hex, Hex, HexHasher, HexEq> pS, pT;

  gS[start]=0; gT[goal]=0;
  open.push({start,0,hfun(start,goal),true});
  open.push({goal,0,hfun(goal,start),false});

  int best = std::numeric_limits<int>::max();
  Hex meetS = start, meetT = goal;
  bool met=false;

  while(!open.empty()){
    Node cur = open.top(); open.pop();
    if (cur.dir){ // expand from start
      if (gS[cur.h] + hfun(cur.h, goal) >= best) continue;
      for (auto n : neighbors(cur.h)){
        if (!g.contains(n) || g.at(n).blocked) continue;
        long cand = long(gS[cur.h]) + g.at(n).terrain_cost;
        if (cand < 0 || cand > std::numeric_limits<int>::max()) continue;
        int tentative = int(cand);
        if (!gS.count(n) || tentative < gS[n]){
          gS[n]=tentative; pS[n]=cur.h;
          open.push({n, tentative, tentative + hfun(n, goal), true});
          if (gT.count(n)){
            int total = tentative + gT[n];
            if (total < best){ best = total; meetS = n; meetT = n; met=true; }
          }
        }
      }
    } else { // expand from goal
      if (gT[cur.h] + hfun(cur.h, start) >= best) continue;
      for (auto n : neighbors(cur.h)){
        if (!g.contains(n) || g.at(n).blocked) continue;
        long cand = long(gT[cur.h]) + g.at(n).terrain_cost;
        if (cand < 0 || cand > std::numeric_limits<int>::max()) continue;
        int tentative = int(cand);
        if (!gT.count(n) || tentative < gT[n]){
          gT[n]=tentative; pT[n]=cur.h;
          open.push({n, tentative, tentative + hfun(n, start), false});
          if (gS.count(n)){
            int total = tentative + gS[n];
            if (total < best){ best = total; meetS = n; meetT = n; met=true; }
          }
        }
      }
    }
  }

  if (!met) return {{},0,false};

  // reconstruct path from start->meet and meet->goal
  std::vector<Hex> left, right;
  Hex x = meetS; while (!(x==start)) { left.push_back(x); x = pS[x]; }
  left.push_back(start);
  std::reverse(left.begin(), left.end());

  Hex y = meetT; while (!(y==goal)) { right.push_back(pT[y]); y = pT[y]; }
  // right currently from meet->goal inclusive; ensure overlap handled
  std::vector<Hex> path = left;
  for (size_t i=1;i<right.size();++i) path.push_back(right[i]);

  return {path, best, true};
}

} // namespace hypergrid

// ===== value_iteration.hpp =====
// SPDX-License-Identifier: Apache-2.0

#include "hex.hpp"
#include <cmath>

namespace hypergrid {

struct PolicyResult {
  std::unordered_map<Hex, Hex, HexHasher, HexEq> policy; // best neighbor
  std::unordered_map<Hex, double, HexHasher, HexEq> value;
};

inline PolicyResult value_iteration(const Grid& g, double gamma=0.95, double epsilon=1e-4) {
  // reward = -terrain_cost; blocked cells excluded
  std::unordered_map<Hex, double, HexHasher, HexEq> V;
  // init zeros
  for (int r=-g.radius; r<=g.radius; ++r) {
    for (int q=-g.radius; q<=g.radius; ++q) {
      Hex h{q,r};
      if (!g.contains(h) || g.at(h).blocked) continue;
      V[h] = 0.0;
    }
  }
  auto actions = [&](Hex h){
    std::vector<Hex> out;
    for (auto n : neighbors(h)) if (g.contains(n) && !g.at(n).blocked) out.push_back(n);
    return out;
  };

  while (true) {
    double delta = 0.0;
    for (auto& kv : V) {
      Hex h = kv.first;
      double best = -1e18;
      for (auto n : actions(h)) {
        double rwd = -static_cast<double>(g.at(n).terrain_cost);
        best = std::max(best, rwd + gamma * V[n]);
      }
      double newv = best;
      delta = std::max(delta, std::fabs(newv - kv.second));
      kv.second = newv;
    }
    if (delta < epsilon) break;
  }

  std::unordered_map<Hex, Hex, HexHasher, HexEq> P;
  for (auto& kv : V) {
    Hex h = kv.first;
    double best = -1e18; Hex bestn = h;
    for (auto n : actions(h)) {
      double rwd = -static_cast<double>(g.at(n).terrain_cost);
      double score = rwd + gamma * V[n];
      if (score > best) { best = score; bestn = n; }
    }
    P[h] = bestn;
  }
  return {std::move(P), std::move(V)};
}

} // namespace hypergrid

// ===== climate.hpp =====
// SPDX-License-Identifier: Apache-2.0

#include "hex.hpp"

namespace hypergrid {

struct ClimateState {
  std::unordered_map<Hex, double, HexHasher, HexEq> temp;
  std::unordered_map<Hex, double, HexHasher, HexEq> moisture;
};

inline ClimateState climate_step(const Grid& g, const ClimateState& s, double alpha=0.1) {
  ClimateState out = s;
  auto avg_nb = [&](auto& map, Hex h){
    double sum = 0.0; int cnt=0;
    for (auto n : neighbors(h)) if (g.contains(n) && !g.at(n).blocked) { sum += map.at(n); ++cnt; }
    return cnt ? sum / cnt : map.at(h);
  };
  for (int r=-g.radius; r<=g.radius; ++r) {
    for (int q=-g.radius; q<=g.radius; ++q) {
      Hex h{q,r};
      if (!g.contains(h) || g.at(h).blocked) continue;
      out.temp[h] = (1.0 - alpha) * s.temp.at(h) + alpha * avg_nb(s.temp, h);
      out.moisture[h] = (1.0 - alpha) * s.moisture.at(h) + alpha * avg_nb(s.moisture, h);
    }
  }
  return out;
}

} // namespace hypergrid


#ifdef HYPERGRID_ENABLE_PARALLEL
#include <thread>
#include <future>
inline ClimateState climate_step_parallel(const Grid& g, const ClimateState& s, double alpha=0.1, int workers=0) {
  if (workers<=0) workers = std::max(1u, std::thread::hardware_concurrency());
  ClimateState out = s;
  auto avg_nb = [&](auto& map, Hex h){
    double sum = 0.0; int cnt=0;
    for (auto n : neighbors(h)) if (g.contains(n) && !g.at(n).blocked) { sum += map.at(n); ++cnt; }
    return cnt ? sum / cnt : map.at(h);
  };
  std::vector<std::future<void>> fut;
  int R = g.radius;
  for (int wi=0; wi<workers; ++wi){
    fut.push_back(std::async(std::launch::async, [&, wi]{
      for (int r=-R+wi; r<=R; r+=workers) {
        for (int q=-R; q<=R; ++q) {
          Hex h{q,r};
          if (!g.contains(h) || g.at(h).blocked) continue;
          out.temp[h] = (1.0 - alpha) * s.temp.at(h) + alpha * avg_nb(s.temp, h);
          out.moisture[h] = (1.0 - alpha) * s.moisture.at(h) + alpha * avg_nb(s.moisture, h);
        }
      }
    }));
  }
  for (auto& f : fut) f.get();
  return out;
}
#endif


#ifdef HYPERGRID_USE_OPENMP
#include <omp.h>
inline ClimateState climate_step_parallel_omp(const Grid& g, const ClimateState& s, double alpha=0.1) {
  ClimateState out = s;
  auto avg_nb = [&](auto& map, Hex h){
    double sum = 0.0; int cnt=0;
    for (auto n : neighbors(h)) if (g.contains(n) && !g.at(n).blocked) { sum += map.at(n); ++cnt; }
    return cnt ? sum / cnt : map.at(h);
  };
  int R = g.radius;
#pragma omp parallel for schedule(static)
  for (int r=-R; r<=R; ++r) {
    for (int q=-R; q<=R; ++q) {
      Hex h{q,r};
      if (!g.contains(h) || g.at(h).blocked) continue;
      out.temp[h] = (1.0 - alpha) * s.temp.at(h) + alpha * avg_nb(s.temp, h);
      out.moisture[h] = (1.0 - alpha) * s.moisture.at(h) + alpha * avg_nb(s.moisture, h);
    }
  }
  return out;
}
#endif

// ===== map_io.hpp =====
// SPDX-License-Identifier: Apache-2.0

#include "hex.hpp"
#include <string>
#include <sstream>

namespace hypergrid {

inline std::string save_map_text(const Grid& g){
  std::ostringstream oss;
  oss << "R=" << g.radius << "\n";
  int R = g.radius;
  for (int r=-R; r<=R; ++r){
    for (int q=-R; q<=R; ++q){
      Hex h{q,r}; if (!g.contains(h)) continue;
      const auto& c = g.at(h);
      oss << q << "," << r << ":" << c.terrain_cost << ":" << (c.blocked? "block":"open") << " ";
    }
    oss << "\n";
  }
  return oss.str();
}

// Simple RLE format (line-by-line): header "R=<int> RLE=1"
// Each subsequent line: <q,r>:<cost>:<flag>*<count> separated by spaces.
// Example: "0,0:1:open*3 1,-1:2:block*1"
inline std::string save_map_rle(const Grid& g){
  std::ostringstream oss;
  oss << "R=" << g.radius << " RLE=1\n";
  int R = g.radius;
  for (int r=-R; r<=R; ++r){
    int run_count = 0;
    int last_cost = -1; bool last_block = false; bool have = false;
    for (int q=-R; q<=R; ++q){
      Hex h{q,r};
      if (!g.contains(h)) continue;
      const auto& c = g.at(h);
      if (!have){ last_cost=c.terrain_cost; last_block=c.blocked; run_count=1; have=true; }
      else if (c.terrain_cost==last_cost && c.blocked==last_block){ run_count++; }
      else {
        // emit previous run ending at q-1
        int qstart = q - run_count;
        oss << qstart << "," << r << ":" << last_cost << ":" << (last_block? "block":"open") << "*" << run_count << " ";
        last_cost=c.terrain_cost; last_block=c.blocked; run_count=1;
      }
    }
    if (have){
      int qstart = R - run_count + 1;
      oss << qstart << "," << r << ":" << last_cost << ":" << (last_block? "block":"open") << "*" << run_count << " ";
    }
    oss << "\n";
  }
  return oss.str();
}

inline Grid load_map_rle_from_lines(const std::vector<std::string>& lines){
  if (lines.empty()) throw std::invalid_argument("empty map");
  // first line: R=<int> RLE=1
  int radius = 0;
  {
    auto p = lines[0].find("R=");
    if (p == std::string::npos) throw std::invalid_argument("first line must include R=");
    size_t end = lines[0].find_first_not_of("0123456789", p+2);
    radius = std::stoi(lines[0].substr(p+2, end-(p+2)));
    if (lines[0].find("RLE=1") == std::string::npos) throw std::invalid_argument("missing RLE=1");
  }
  Grid g = make_uniform_grid(radius, 1);
  int R = radius;
  for (size_t i=1;i<lines.size();++i){
    std::istringstream iss(lines[i]);
    std::string tok;
    while (std::getline(iss, tok, ' ')){
      if (tok.empty()) continue;
      auto star = tok.find('*');
      if (star==std::string::npos) throw std::invalid_argument("rle missing *count");
      std::string prefix = tok.substr(0, star);
      int count = std::stoi(tok.substr(star+1));
      auto c1 = prefix.find(':');
      auto c2 = prefix.find(':', c1+1);
      if (c1==std::string::npos || c2==std::string::npos) throw std::invalid_argument("bad token");
      Hex h = parse_hex(prefix.substr(0,c1));
      int cost = std::stoi(prefix.substr(c1+1, c2-c1-1));
      bool blocked = (prefix.substr(c2+1)=="block");
      for (int k=0;k<count;++k){
        Hex p{h.q + k, h.r};
        if (!g.contains(p)) throw std::invalid_argument("rle writes outside grid");
        auto& cell = g.at(p);
        cell.terrain_cost = cost;
        cell.blocked = blocked;
      }
    }
  }
  return g;
}

} // namespace hypergrid


// Binary format HGM1: magic[4]='H','G','M','1', radius(int32 LE), width(int32 LE)
// then for each q in [-R..R], r in [-R..R] if contains: byte flags (bit0 blocked), int32 LE cost.
// Finally CRC32 over all bytes after magic stored as uint32 LE.
[[nodiscard]] inline std::vector<unsigned char> save_map_bin(const Grid& g){
  auto le32=[&](uint32_t v){ return std::array<unsigned char,4>{(unsigned char)(v&0xFF),(unsigned char)((v>>8)&0xFF),(unsigned char)((v>>16)&0xFF),(unsigned char)((v>>24)&0xFF)}; };
  std::vector<unsigned char> buf;
  buf.insert(buf.end(), {'H','G','M','1'});
  auto R = (int32_t)g.radius;
  auto W = (int32_t)(2*g.radius+1);
  auto rbytes = le32((uint32_t)R);
  auto wbytes = le32((uint32_t)W);
  buf.insert(buf.end(), rbytes.begin(), rbytes.end());
  buf.insert(buf.end(), wbytes.begin(), wbytes.end());
  for (int r=-g.radius; r<=g.radius; ++r){
    for (int q=-g.radius; q<=g.radius; ++q){
      Hex h{q,r}; if (!g.contains(h)) continue;
      unsigned char flags = g.at(h).blocked ? 1u : 0u;
      buf.push_back(flags);
      auto cbytes = le32((uint32_t)g.at(h).terrain_cost);
      buf.insert(buf.end(), cbytes.begin(), cbytes.end());
    }
  }
  // CRC32
  auto crc32 = [](const unsigned char* data, size_t len){
    uint32_t crc = 0xFFFFFFFFu;
    for (size_t i=4; i<len; ++i){ // start after magic
      crc ^= data[i];
      for (int k=0;k<8;++k){
        uint32_t mask = -(crc & 1u);
        crc = (crc >> 1) ^ (0xEDB88320u & mask);
      }
    }
    return ~crc;
  };
  uint32_t crc = crc32(buf.data(), buf.size());
  auto cbytes = le32(crc);
  buf.insert(buf.end(), cbytes.begin(), cbytes.end());
  return buf;
}

[[nodiscard]] inline Grid load_map_bin(const std::vector<unsigned char>& buf){
  auto need = [&](size_t n){ if (buf.size() < n) throw std::invalid_argument("bin map too small"); };
  need(12);
  if (!(buf[0]=='H' && buf[1]=='G' && buf[2]=='M' && buf[3]=='1')) throw std::invalid_argument("bad magic");
  auto read32=[&](size_t off){ return (uint32_t)buf[off] | ((uint32_t)buf[off+1]<<8) | ((uint32_t)buf[off+2]<<16) | ((uint32_t)buf[off+3]<<24); };
  uint32_t radius = read32(4);
  uint32_t width  = read32(8);
  // Verify CRC
  if (buf.size() < 12 + (size_t)width*width*5 + 4) throw std::invalid_argument("bin map truncated");
  auto crc_calc = [&](const unsigned char* data, size_t len){
    uint32_t crc = 0xFFFFFFFFu;
    for (size_t i=4; i<len-4; ++i){ // exclude magic and last crc
      crc ^= data[i];
      for (int k=0;k<8;++k){
        uint32_t mask = -(crc & 1u);
        crc = (crc >> 1) ^ (0xEDB88320u & mask);
      }
    }
    return ~crc;
  };
  uint32_t expected = read32(buf.size()-4);
  uint32_t got = crc_calc(buf.data(), buf.size());
  if (expected != got) throw std::invalid_argument("crc mismatch");
  Grid g = make_uniform_grid((int)radius, 1);
  size_t off = 12;
  for (int r=-(int)radius; r<=(int)radius; ++r){
    for (int q=-(int)radius; q<=(int)radius; ++q){
      Hex h{q,r}; if (!g.contains(h)) continue;
      unsigned char flags = buf[off++];
      uint32_t cost = read32(off); off+=4;
      auto& cell = g.at(h);
      cell.blocked = (flags & 1u) != 0u;
      cell.terrain_cost = (int)cost;
    }
  }
  return g;
}

// ===== metrics.hpp =====
// SPDX-License-Identifier: Apache-2.0

#include <atomic>
#include <cstdint>
#include <string>
#include <unordered_map>
#include <mutex>
#include <vector>

namespace hypergrid {

struct Counter {
  std::atomic<long long> value{0};
  void inc(long long v=1) noexcept { value.fetch_add(v, std::memory_order_relaxed); }
  long long get() const noexcept { return value.load(std::memory_order_relaxed); }
};

class MetricsRegistry {
  std::unordered_map<std::string, Counter*> counters_;
  std::mutex mu_;
public:
  ~MetricsRegistry(){ for (auto& kv : counters_) delete kv.second; }
  Counter& counter(const std::string& name){
    std::lock_guard<std::mutex> lk(mu_);
    auto it = counters_.find(name);
    if (it!=counters_.end()) return *it->second;
    auto* c = new Counter();
    counters_[name] = c;
    return *c;
  }
  std::vector<std::pair<std::string,long long>> snapshot() const {
    std::vector<std::pair<std::string,long long>> out;
    for (auto& kv : counters_) out.emplace_back(kv.first, kv.second->value.load());
    return out;
  }
};

} // namespace hypergrid

// ===== logger.hpp =====
// SPDX-License-Identifier: Apache-2.0

#include <chrono>
#include <cstdio>
#include <string>
#include <vector>

namespace hypergrid {

enum class LogLevel { Trace, Debug, Info, Warn, Error };

inline const char* level_name(LogLevel l){
  switch(l){
    case LogLevel::Trace: return "trace"; case LogLevel::Debug: return "debug";
    case LogLevel::Info: return "info"; case LogLevel::Warn: return "warn";
    default: return "error";
  }
}

inline void log_json(LogLevel lvl, const std::string& msg){
  using clock=std::chrono::system_clock;
  auto t = std::chrono::duration_cast<std::chrono::milliseconds>(clock::now().time_since_epoch()).count();
  std::fprintf(stdout, "{"t":%lld,"level":"%s","msg":"", (long long)t, level_name(lvl));
  for (char c: msg){ if (c=='"') std::fputc('\', stdout); std::fputc(c, stdout); }
  std::fprintf(stdout, ""}\n"); std::fflush(stdout);
}

} // namespace hypergrid

// ===== render.hpp =====
// SPDX-License-Identifier: Apache-2.0

#include <vector>
#include <fstream>
#include <unordered_set>
#include "hex.hpp"

namespace hypergrid {

inline void render_ppm(const Grid& g, const std::vector<Hex>& path, const std::string& file){
  // Simple square rasterization of axial coordinates onto an offset grid.
  int R = g.radius;
  int W = 2*R+1, H = 2*R+1;
  std::unordered_set<long long> is_path;
  auto key=[&](Hex h){ return (static_cast<long long>(h.q)<<32) ^ (h.r & 0xffffffffll); };
  for (auto h : path) is_path.insert(key(h));

  std::ofstream out(file, std::ios::binary);
  out << "P6\n" << W << " " << H << "\n255\n";
  for (int y=0;y<H;++y){
    for (int x=0;x<W;++x){
      Hex h{x-R, y-R};
      unsigned char r=230,gc=230,b=230; // background
      if (!g.contains(h) || g.at(h).blocked){ r=40; gc=40; b=40; }
      else {
        int c = g.at(h).terrain_cost;
        r = (unsigned char)std::min(255, 50 + c*20);
        gc = (unsigned char)std::min(255, 200 - c*10);
        b = (unsigned char)std::min(255, 50 + c*5);
      }
      if (is_path.count(key(h))) { r=255; gc=32; b=32; } // path in red
      out.write(reinterpret_cast<char*>(&r),1);
      out.write(reinterpret_cast<char*>(&gc),1);
      out.write(reinterpret_cast<char*>(&b),1);
    }
  }
}
} // namespace hypergrid

// ===== version.hpp =====
// SPDX-License-Identifier: Apache-2.0

#define HYPERGRID_VERSION_MAJOR 1
#define HYPERGRID_VERSION_MINOR 1
#define HYPERGRID_VERSION_PATCH 0
#define HYPERGRID_VERSION_STRING "1.1.0"

// ===== contracts.hpp =====
// SPDX-License-Identifier: Apache-2.0

#include <cstdlib>
#include <stdexcept>
#include <string>
#ifndef HYPERGRID_NO_EXCEPTIONS
  #define HG_THROW(msg) throw std::runtime_error(std::string("HyperGrid: ")+ (msg))
#else
  #define HG_THROW(msg) std::abort()
#endif
#ifndef NDEBUG
  #define HG_ASSERT(cond, msg) do { if(!(cond)) HG_THROW(msg); } while(0)
#else
  #define HG_ASSERT(cond, msg) do { (void)sizeof(cond); } while(0)
#endif
#define HG_EXPECT(cond, msg) HG_ASSERT(cond, msg)
