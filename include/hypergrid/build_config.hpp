#pragma once
// Introspect selected build-time toggles (defined by CMake options / user flags)
#if defined(HYPERGRID_HARDENING)
  #define HG_CFG_HARDENING 1
#else
  #define HG_CFG_HARDENING 0
#endif
#if defined(HYPERGRID_ENABLE_LTO)
  #define HG_CFG_LTO 1
#else
  #define HG_CFG_LTO 0
#endif
#if defined(HYPERGRID_PGO_GENERATE) || defined(HYPERGRID_PGO_USE)
  #define HG_CFG_PGO 1
#else
  #define HG_CFG_PGO 0
#endif
