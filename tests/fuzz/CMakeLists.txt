cmake_minimum_required(VERSION 3.20)
project(HyperGridFuzz LANGUAGES CXX)

option(ENABLE_FUZZ "Build fuzz targets" OFF)

if (NOT ENABLE_FUZZ)
  return()
endif()

add_executable(fuzz_astar tests/fuzz/fuzz_astar.cpp)
target_include_directories(fuzz_astar PRIVATE src/include)
target_link_libraries(fuzz_astar PRIVATE hypergrid)
if (CMAKE_CXX_COMPILER_ID MATCHES "Clang|GNU")
  target_compile_options(fuzz_astar PRIVATE -fsanitize=fuzzer,address,undefined -fno-omit-frame-pointer)
  target_link_options(fuzz_astar PRIVATE -fsanitize=fuzzer,address,undefined)
endif()
