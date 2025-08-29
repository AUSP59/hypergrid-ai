// SPDX-License-Identifier: Apache-2.0
#include <pybind11/pybind11.h>
#include <pybind11/stl.h>
#include <hypergrid/astar.hpp>
namespace py = pybind11;

PYBIND11_MODULE(hypergrid_ai, m) {
  m.doc() = "Python bindings for HyperGrid-AI (minimal demo)";
  m.def("astar_path_length", [](int w, int h, std::pair<int,int> s, std::pair<int,int> g){
      hypergrid::HexGrid grid(w,h);
      auto path = hypergrid::astar(grid, s, g);
      return (int)path.size();
  }, "Compute A* path length on a WxH hex grid");
}
