// SPDX-License-Identifier: Apache-2.0
#pragma once
#include "hex.hpp"
#include <string>
#include <sstream>

namespace hypergrid {

inline std::string dot_from_path(const std::vector<Hex>& path){
  std::ostringstream oss;
  oss << "graph hypergrid_path {\n  node [shape=circle,fontsize=10];\n";
  for (size_t i=0;i<path.size();++i){
    auto h = path[i];
    oss << "  ""<<h.q<<","<<h.r<<"";\n";
    if (i>0){
      auto p = path[i-1];
      oss << "  ""<<p.q<<","<<p.r<<"" -- ""<<h.q<<","<<h.r<<"";\n";
    }
  }
  oss << "}\n";
  return oss.str();
}

} // namespace hypergrid
