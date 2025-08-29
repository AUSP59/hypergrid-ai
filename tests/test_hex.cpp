// SPDX-License-Identifier: Apache-2.0
#include <stdexcept>
#include <cassert>
#include "hypergrid/hex.hpp"
#include "hypergrid/astar.hpp"
#include "hypergrid/value_iteration.hpp"
#include "hypergrid/climate.hpp"
using namespace hypergrid;

static void run_hex() {
  
  Hex a{0,0}, b{1,-1};
  if (hex_distance(a,b) != 1) throw std::runtime_error("distance wrong");
  auto nb = neighbors(a);
  bool seen=false; for (auto h : nb) if (h==b) seen=true;
  if (!seen) throw std::runtime_error("neighbor missing");

}
struct _auto_hex { _auto_hex() { run_hex(); } } _inst_hex;

// Property: triangle inequality for hex distance
#include <cmath>
static void run_prop_hex_triangle(){
  for (int a=-3;a<=3;++a) for (int b=-3;b<=3;++b)
  for (int c=-3;c<=3;++c) for (int d=-3;d<=3;++d){
    Hex A{a,b}; Hex B{c,d};
    Hex O{0,0};
    if (hex_distance(A,B) > hex_distance(A,O) + hex_distance(O,B)) throw std::runtime_error("triangle violated");
  }
}
struct _auto_prop_hex_triangle { _auto_prop_hex_triangle(){ run_prop_hex_triangle(); } } _inst_prop_hex_triangle;

