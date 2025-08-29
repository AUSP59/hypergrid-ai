// SPDX-License-Identifier: Apache-2.0
#pragma once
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
