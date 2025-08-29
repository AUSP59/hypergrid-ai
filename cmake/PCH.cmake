option(HYPERGRID_PCH "Enable precompiled headers for faster builds" OFF)

function(hg_enable_pch target)
  if (NOT HYPERGRID_PCH)
    return()
  endif()
  include(CheckCXXCompilerFlag)
  if (CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang|AppleClang|MSVC")
    target_precompile_headers(${target} PRIVATE
      <vector>
      <string>
      <cstdint>
      <memory>
    )
  endif()
endfunction()
