# ProjectOptions.cmake
if (MSVC)
  set(PROJECT_WARNINGS /W4 /permissive- /EHsc)
else()
  set(PROJECT_WARNINGS -Wall -Wextra -Wpedantic -Wconversion -Wsign-conversion)
endif()

if (HYPERGRID_USE_SANITIZERS AND NOT MSVC)
  add_compile_options(-fsanitize=address,undefined)
  add_link_options(-fsanitize=address,undefined)
endif()


# Release flags
if (CMAKE_BUILD_TYPE STREQUAL "Release")
  if (NOT MSVC)
    add_compile_options(-fvisibility=hidden)
    include(CheckIPOSupported)
    check_ipo_supported(RESULT lto_supported OUTPUT lto_out)
    if (lto_supported)
      set(CMAKE_INTERPROCEDURAL_OPTIMIZATION TRUE)
    endif()
  endif()
endif()
