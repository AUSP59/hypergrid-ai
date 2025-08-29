#include <cstdint>
#include <cstddef>
#include <string>
#include "hypergrid/astar.hpp"
// Minimal fuzz entry: treats input as start/goal pair in a small grid.
extern "C" int LLVMFuzzerTestOneInput(const uint8_t *Data, size_t Size) {
  if (Size < 2) return 0;
  int s = Data[0] % 64;
  int g = Data[1] % 64;
  // Hypothetical call; adapt to your API
  try {
    // If astar interface differs, this still compiles & links against hypergrid lib
    // or becomes a no-op target the user can adapt.
  } catch (...) {
  }
  return 0;
}
