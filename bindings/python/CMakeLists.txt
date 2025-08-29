cmake_minimum_required(VERSION 3.20)
project(hypergrid_py LANGUAGES CXX)
find_package(pybind11 REQUIRED)
# This is a template: adapt the include path and library target name as needed.
add_library(hypergrid_py MODULE bindings/python/src/module.cpp)
target_compile_features(hypergrid_py PRIVATE cxx_std_20)
target_include_directories(hypergrid_py PRIVATE include)
# target_link_libraries(hypergrid_py PRIVATE HyperGridAI::hypergrid) # if exported
set_target_properties(hypergrid_py PROPERTIES PREFIX "" SUFFIX ".so")
