// SPDX-License-Identifier: Apache-2.0
#pragma once
#include "hex.hpp"
#include <string>
#include <sstream>
#include <cmath>

namespace hypergrid {

inline std::pair<double,double> axial_to_xy(Hex h){
  // pointy-top hex axial -> 2D (unit hex)
  double x = std::sqrt(3.0) * (h.q + h.r/2.0);
  double y = 1.5 * h.r;
  return {x,y};
}

inline std::string geojson_line(const std::vector<Hex>& path){
  std::ostringstream oss;
  oss << "{"type":"FeatureCollection","features":[{"type":"Feature","geometry":{"type":"LineString","coordinates":[";
  for (size_t i=0;i<path.size();++i){
    auto xy = axial_to_xy(path[i]);
    oss << "[" << xy.first << "," << xy.second << "]";
    if (i+1<path.size()) oss << ",";
  }
  oss << "]},"properties":{}}]}";
  return oss.str();
}

} // namespace hypergrid
