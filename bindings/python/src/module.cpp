#include <pybind11/pybind11.h>
namespace py = pybind11;
PYBIND11_MODULE(hypergrid_ai, m) {
  m.doc() = "HyperGrid-AI Python bindings (template)";
  m.def("version", [](){ return "0.0.0"; });
}
