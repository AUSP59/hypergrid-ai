cmake_minimum_required(VERSION 3.20)
project(HyperGridExamples LANGUAGES CXX)
add_executable(hg_hello examples/hello.cpp)
target_compile_features(hg_hello PRIVATE cxx_std_20)
