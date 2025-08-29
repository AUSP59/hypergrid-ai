// SPDX-License-Identifier: Apache-2.0
#pragma once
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


[[nodiscard]] inline std::string save_map_json(const Grid& g){
  std::ostringstream oss;
  oss << "{\n  \"radius\": " << g.radius << ",\n  \"cells\": [\n";
  bool first=true;
  for (int r=-g.radius; r<=g.radius; ++r){
    for (int q=-g.radius; q<=g.radius; ++q){
      Hex h{q,r}; if (!g.contains(h)) continue;
      if (!first) oss << ",\n";
      first=false;
      const auto& c = g.at(h);
      oss << "    {\"q\": "<<q<<", \"r\": "<<r<<", \"cost\": "<<c.terrain_cost<<", \"blocked\": "<<(c.blocked?"true":"false")<<"}";
    }
  }
  oss << "\n  ]\n}\n";
  return oss.str();
}

inline Grid load_map_json(const std::string& s){
  // Very simple, tolerant parser for our fixed schema
  auto find = [&](const std::string& key, size_t pos=0){ return s.find(key, pos); };
  auto eat_int = [&](size_t &i){
    while (i<s.size() && (s[i]==' '||s[i]==':'||s[i]==','||s[i]=='{'||s[i]=='\n')) ++i;
    size_t j=i; while (j<s.size() && (s[j]=='-' || (s[j]>='0'&&s[j]<='9'))) ++j;
    int v = std::stoi(s.substr(i, j-i)); i=j; return v;
  };
  auto eat_bool = [&](size_t &i){
    while (i<s.size() && (s[i]==' '||s[i]==':'||s[i]==',')) ++i;
    if (s.compare(i,4,"true")==0){ i+=4; return true; }
    if (s.compare(i,5,"false")==0){ i+=5; return false; }
    throw std::invalid_argument("bad bool");
  };
  size_t p = find("\"radius\"");
  if (p==std::string::npos) throw std::invalid_argument("json missing radius");
  p = s.find(':', p)+1;
  int R = eat_int(p);
  Grid g = make_uniform_grid(R, 1);
  size_t cpos = find("\"cells\"");
  if (cpos==std::string::npos) throw std::invalid_argument("json missing cells");
  cpos = s.find('[', cpos)+1;
  while (true){
    size_t qpos = find("\"q\"", cpos);
    if (qpos==std::string::npos) break;
    size_t ip = s.find(':', qpos)+1;
    int q = eat_int(ip);
    size_t rpos = find("\"r\"", ip);
    ip = s.find(':', rpos)+1;
    int r = eat_int(ip);
    size_t cpos2 = find("\"cost\"", ip);
    ip = s.find(':', cpos2)+1;
    int cost = eat_int(ip);
    size_t bpos = find("\"blocked\"", ip);
    ip = s.find(':', bpos)+1;
    bool blocked = eat_bool(ip);
    Hex h{q,r}; if (!g.contains(h)) continue;
    auto& cell = g.at(h);
    cell.terrain_cost = cost;
    cell.blocked = blocked;
    cpos = ip;
  }
  return g;
}
