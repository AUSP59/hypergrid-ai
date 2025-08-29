#include "hypergrid/version.hpp"
extern "C" const char* hypergrid_version_c(void) {
  return hypergrid::version();
}
