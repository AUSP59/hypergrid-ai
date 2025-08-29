# Optional safety hardening toggles (do not force defaults)
option(HYPERGRID_ENABLE_ASSERTS "Enable runtime asserts even in Release" OFF)
option(HYPERGRID_ENABLE_FORTIFY "Enable _FORTIFY_SOURCE where supported" OFF)

if (HYPERGRID_ENABLE_ASSERTS)
  if (MSVC)
    # MSVC doesn't use NDEBUG the same way; rely on /D in toolchain
  else()
    add_compile_definitions(HYPERGRID_ASSERTS=1)
  endif()
endif()

if (HYPERGRID_ENABLE_FORTIFY AND (CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang"))
  add_compile_definitions(_FORTIFY_SOURCE=3)
  add_compile_options(-O2) # Fortify requires optimizations
endif()
