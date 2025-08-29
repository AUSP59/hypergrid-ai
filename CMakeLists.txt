cmake_minimum_required(VERSION 3.20)
project(HyperGridAI VERSION 0.1.0 LANGUAGES CXX)








# --- DEFAULT_SYMBOL_VISIBILITY & RPATH hardening ---
# Hide symbols by default; only export via target-specific settings
set(CMAKE_C_VISIBILITY_PRESET hidden)
set(CMAKE_CXX_VISIBILITY_PRESET hidden)
set(CMAKE_VISIBILITY_INLINES_HIDDEN ON)

# RPATH/RUNPATH hygiene
set(CMAKE_SKIP_BUILD_RPATH TRUE)
set(CMAKE_BUILD_WITH_INSTALL_RPATH FALSE)
set(CMAKE_INSTALL_RPATH "")
set(CMAKE_INSTALL_RPATH_USE_LINK_PATH FALSE)
# --- end visibility & rpath ---

# --- Strict build & ccache (optional) ---
option(HYPERGRID_STRICT_BUILD "Treat warnings as errors (recommended in CI)" OFF)
if (HYPERGRID_STRICT_BUILD)
  if (CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
    add_compile_options(-Werror -Wall -Wextra -Wpedantic)
  elseif (MSVC)
    add_compile_options(/W4 /WX)
  endif()
endif()

# ccache support if available
find_program(CCACHE_PROGRAM ccache)
if (CCACHE_PROGRAM)
  message(STATUS "Enabling ccache launcher")
  set(CMAKE_C_COMPILER_LAUNCHER   ${CCACHE_PROGRAM})
  set(CMAKE_CXX_COMPILER_LAUNCHER ${CCACHE_PROGRAM})
endif()
# --- End strict & ccache ---

# --- Generated version header ---
find_package(Git QUIET)
set(HG_GIT_SHA "unknown")
if (GIT_FOUND)
  execute_process(COMMAND ${GIT_EXECUTABLE} rev-parse --short HEAD
                  WORKING_DIRECTORY ${CMAKE_SOURCE_DIR}
                  OUTPUT_VARIABLE HG_GIT_SHA
                  OUTPUT_STRIP_TRAILING_WHITESPACE ERROR_QUIET)
endif()
configure_file(${CMAKE_SOURCE_DIR}/include/hypergrid/version_build.hpp.in
               ${CMAKE_BINARY_DIR}/include/hypergrid/generated/version_build.hpp @ONLY)
include_directories(${CMAKE_BINARY_DIR}/include)
# --- End generated header ---

# --- HARDENING FLAGS (portable) ---
set(HARDENING TRUE CACHE BOOL "Enable hardening flags in Release")
if (HARDENING AND CMAKE_BUILD_TYPE STREQUAL "Release")
  if (CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
    add_compile_options(-fstack-protector-strong -D_FORTIFY_SOURCE=2 -fPIC -fno-plt)
    add_link_options(-Wl,-z,relro -Wl,-z,now)
  elseif (MSVC)
    add_compile_options(/guard:cf /Qspectre)
  endif()
endif()
# --- END HARDENING FLAGS ---

# --- Reproducible builds (portable) ---
# Respect SOURCE_DATE_EPOCH for generated files when possible
if(DEFINED ENV{SOURCE_DATE_EPOCH})
  set(SOURCE_DATE_EPOCH $ENV{SOURCE_DATE_EPOCH})
endif()

# Deterministic builds per toolchain
if (CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
  add_compile_options(
    -ffunction-sections -fdata-sections
    -fno-record-gcc-switches
    -fmacro-prefix-map=${CMAKE_SOURCE_DIR}=.
    -ffile-prefix-map=${CMAKE_SOURCE_DIR}=.
  )
  add_link_options(-Wl,--build-id=sha1)
elseif (CMAKE_CXX_COMPILER_ID STREQUAL "MSVC")
  add_compile_options(/Zc:inline /Zc:__cplusplus /external:W0)
  add_link_options(/Brepro)
endif()

# Enable LTO in Release if supported (can be toggled off by env)
option(HYPERGRID_ENABLE_LTO "Enable link-time optimization in Release" ON)
include(CheckIPOSupported)
check_ipo_supported(RESULT ipo_supported OUTPUT ipo_msg)
if (ipo_supported AND HYPERGRID_ENABLE_LTO AND CMAKE_BUILD_TYPE STREQUAL "Release")
  set(CMAKE_INTERPROCEDURAL_OPTIMIZATION TRUE)
endif()
# --- End reproducible builds ---

include(${CMAKE_SOURCE_DIR}/cmake/PreventInSourceBuilds.cmake)
include(${CMAKE_SOURCE_DIR}/cmake/ProjectOptions.cmake)
include(${CMAKE_SOURCE_DIR}/cmake/EnableCcache.cmake)

# Options
option(HYPERGRID_ENABLE_TESTS "Build tests" ON)
option(HYPERGRID_ENABLE_BENCHMARKS "Build benchmarks" ON)
option(HYPERGRID_ENABLE_FUZZING "Build fuzz targets" OFF)
option(HYPERGRID_ENABLE_PARALLEL "Enable parallel climate kernels" OFF)
option(HYPERGRID_ENABLE_QT "Build Qt6 UI (optional)" OFF)
option(HYPERGRID_USE_SANITIZERS "Enable sanitizers" OFF)
option(HYPERGRID_USE_OPENMP "Enable OpenMP for parallel climate" OFF)

# Library
add_library(hypergrid ${BUILD_SHARED_LIBS} 
    src/hex.cpp
    src/astar.cpp
    src/value_iteration.cpp
    src/climate.cpp
)
target_include_directories(hypergrid PUBLIC include)
target_compile_features(hypergrid PUBLIC cxx_std_20)
target_compile_options(hypergrid PRIVATE ${PROJECT_WARNINGS})
target_compile_definitions(hypergrid PRIVATE $<$<CONFIG:Release>:NDEBUG>)
set_target_properties(hypergrid PROPERTIES OUTPUT_NAME "hypergrid")

# CLI
add_executable(hypergrid-cli apps/hypergrid_cli.cpp)
target_link_libraries(hypergrid-cli PRIVATE hypergrid)
target_compile_options(hypergrid-cli PRIVATE ${PROJECT_WARNINGS})

# Install
include(GNUInstallDirs)
install(TARGETS hypergrid hypergrid-cli
        RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
        LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
        ARCHIVE DESTINATION ${CMAKE_INSTALL_LIBDIR})
install(DIRECTORY include/ DESTINATION ${CMAKE_INSTALL_INCLUDEDIR})

# Testing
if(HYPERGRID_ENABLE_TESTS)
  enable_testing()
  add_executable(hypergrid-tests
      tests/test_main.cpp
      tests/test_hex.cpp
      tests/test_astar.cpp
      tests/test_value_iteration.cpp
      tests/test_parser.cpp
  )
  target_link_libraries(hypergrid-tests PRIVATE hypergrid)
  add_test(NAME hypergrid-tests COMMAND hypergrid-tests)
endif()

# Benchmarks
if(HYPERGRID_ENABLE_BENCHMARKS)
  add_executable(bench-astar benchmarks/bench_astar.cpp)
  target_link_libraries(bench-astar PRIVATE hypergrid)
endif()

# Fuzz (optional)
if(HYPERGRID_ENABLE_FUZZING)
  add_executable(fuzz-map fuzz/fuzz_map.cpp)
  target_link_libraries(fuzz-map PRIVATE hypergrid)
  target_compile_options(fuzz-map PRIVATE -fsanitize=fuzzer,address,undefined)
  target_link_options(fuzz-map PRIVATE -fsanitize=fuzzer,address,undefined)
endif()

# Qt UI (optional placeholder)
if(HYPERGRID_ENABLE_QT)
  find_package(Qt6 COMPONENTS Widgets REQUIRED)
  qt_standard_project_setup()
  add_executable(hypergrid-qt apps/hypergrid_qt.cpp)
  target_link_libraries(hypergrid-qt PRIVATE hypergrid Qt6::Widgets)
endif()

# Packaging (CPack)
include(CPack)
set(CPACK_PACKAGE_NAME "HyperGridAI")
set(CPACK_PACKAGE_VERSION ${PROJECT_VERSION})
set(CPACK_GENERATOR "TGZ;ZIP")

include(CMakePackageConfigHelpers)
install(TARGETS hypergrid hypergrid-cli
        EXPORT hypergridTargets
        RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
        LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
        ARCHIVE DESTINATION ${CMAKE_INSTALL_LIBDIR})
install(DIRECTORY include/ DESTINATION ${CMAKE_INSTALL_INCLUDEDIR})

install(EXPORT hypergridTargets
  NAMESPACE HyperGrid::
  DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/hypergrid)

configure_package_config_file(${CMAKE_CURRENT_SOURCE_DIR}/cmake/hypergridConfig.cmake.in
  OUTPUT_FILE ${CMAKE_CURRENT_BINARY_DIR}/hypergridConfig.cmake
  INSTALL_DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/hypergrid)

write_basic_package_version_file(${CMAKE_CURRENT_BINARY_DIR}/hypergridConfigVersion.cmake
  VERSION ${PROJECT_VERSION}
  COMPATIBILITY SameMajorVersion)

install(FILES
  ${CMAKE_CURRENT_BINARY_DIR}/hypergridConfig.cmake
  ${CMAKE_CURRENT_BINARY_DIR}/hypergridConfigVersion.cmake
  DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/hypergrid)

# pkg-config
configure_file(${CMAKE_CURRENT_SOURCE_DIR}/cmake/hypergrid.pc.in ${CMAKE_CURRENT_BINARY_DIR}/hypergrid.pc @ONLY)
install(FILES ${CMAKE_CURRENT_BINARY_DIR}/hypergrid.pc DESTINATION ${CMAKE_INSTALL_LIBDIR}/pkgconfig)

if (HYPERGRID_USE_OPENMP)
  find_package(OpenMP REQUIRED)
  if (OpenMP_CXX_FOUND)
    target_link_libraries(hypergrid PRIVATE OpenMP::OpenMP_CXX)
    target_compile_definitions(hypergrid PUBLIC HYPERGRID_USE_OPENMP=1)
  endif()
endif()

# Map generator tool
add_executable(hypergrid-maptool apps/hypergrid_maptool.cpp)
target_link_libraries(hypergrid-maptool PRIVATE hypergrid)
install(TARGETS hypergrid-maptool RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR})

# Install C API
install(FILES include/hypergrid/c_api.h DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}/hypergrid)

# Linux symbol versioning for shared lib
if (UNIX AND NOT APPLE AND BUILD_SHARED_LIBS)
  set_target_properties(hypergrid PROPERTIES LINK_FLAGS
    "-Wl,--version-script=${CMAKE_SOURCE_DIR}/packaging/linux/hypergrid.map")
endif()

add_executable(hypergrid-stress apps/hypergrid_stress.cpp)
target_link_libraries(hypergrid-stress PRIVATE hypergrid)
install(TARGETS hypergrid-stress RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR})

# Install manpage and shell completions
install(FILES docs/man/hypergrid-cli.1 DESTINATION ${CMAKE_INSTALL_MANDIR}/man1)
install(FILES scripts/completion/hypergrid-cli.bash DESTINATION ${CMAKE_INSTALL_DATAROOTDIR}/bash-completion/completions RENAME hypergrid-cli)
install(FILES scripts/completion/hypergrid-cli.zsh DESTINATION ${CMAKE_INSTALL_DATAROOTDIR}/zsh/site-functions RENAME _hypergrid-cli)
install(FILES scripts/completion/hypergrid-cli.fish DESTINATION ${CMAKE_INSTALL_DATAROOTDIR}/fish/vendor_completions.d RENAME hypergrid-cli.fish)

install(FILES docs/man/hypergrid-maptool.1 DESTINATION ${CMAKE_INSTALL_MANDIR}/man1)

add_executable(hypergrid-validate apps/hypergrid_validate.cpp)
target_link_libraries(hypergrid-validate PRIVATE hypergrid)
install(TARGETS hypergrid-validate RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR})

# Define export macro when building library on Windows
target_compile_definitions(hypergrid PUBLIC HYPERGRID_BUILD=1)

# Install amalgamated single header
install(DIRECTORY ${CMAKE_SOURCE_DIR}/single_include/ DESTINATION ${CMAKE_INSTALL_INCLUDEDIR})

option(HYPERGRID_NO_EXCEPTIONS "Build without C++ exceptions" OFF)
option(HYPERGRID_NO_RTTI "Build without RTTI" OFF)
if (HYPERGRID_NO_EXCEPTIONS)
  if (MSVC)
    add_compile_options(/EHs-c-)
  else()
    add_compile_options(-fno-exceptions)
  endif()
  target_compile_definitions(hypergrid PUBLIC HYPERGRID_NO_EXCEPTIONS=1)
endif()
if (HYPERGRID_NO_RTTI)
  if (MSVC)
    add_compile_options(/GR-)
  else()
    add_compile_options(-fno-rtti)
  endif()
endif()

add_executable(hypergrid-batch apps/hypergrid_batch.cpp)
target_link_libraries(hypergrid-batch PRIVATE hypergrid)
install(TARGETS hypergrid-batch RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR})

option(HYPERGRID_REPRODUCIBLE "Enable reproducible build flags" OFF)
if (HYPERGRID_REPRODUCIBLE)
  if (CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang|AppleClang")
    add_compile_options(-ffile-prefix-map=${CMAKE_SOURCE_DIR}=. -fdebug-prefix-map=${CMAKE_SOURCE_DIR}=.)
  endif()
endif()

add_executable(hypergrid-gen apps/hypergrid_gen.cpp)
target_link_libraries(hypergrid-gen PRIVATE hypergrid)
install(TARGETS hypergrid-gen RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR})

add_executable(hypergrid-verify apps/hypergrid_verify.cpp)
target_link_libraries(hypergrid-verify PRIVATE hypergrid)
install(TARGETS hypergrid-verify RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR})

add_executable(hypergrid-sdf apps/hypergrid_sdf.cpp)
target_link_libraries(hypergrid-sdf PRIVATE hypergrid)
install(TARGETS hypergrid-sdf RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR})

option(HYPERGRID_ENABLE_LTO "Enable link-time optimization (if supported)" OFF)
include(CheckIPOSupported)
check_ipo_supported(RESULT lto_supported OUTPUT lto_output)
if (HYPERGRID_ENABLE_LTO AND lto_supported)
  set(CMAKE_INTERPROCEDURAL_OPTIMIZATION ON)
endif()

install(DIRECTORY schemas/ DESTINATION ${CMAKE_INSTALL_DATADIR}/hypergrid/schemas)
install(FILES docs/WHITEPAPER.md docs/DYNAMIC-PLANNING.md docs/MULTI-OBJECTIVE.md docs/TURN-BUDGETS.md docs/VERIFICATION.md docs/FRINGE.md DESTINATION ${CMAKE_INSTALL_DOCDIR})

option(HYPERGRID_ENABLE_HARDENING "Enable hardening flags" OFF)
option(HYPERGRID_PEDANTIC "Enable -Wall/-Wextra/-Wpedantic" ON)
if (HYPERGRID_PEDANTIC)
  if (MSVC)
    add_compile_options(/W4)
  else()
    add_compile_options(-Wall -Wextra -Wpedantic)
  endif()
endif()
if (HYPERGRID_ENABLE_HARDENING AND NOT MSVC)
  add_compile_options(-fstack-protector-strong -D_FORTIFY_SOURCE=3 -D_GLIBCXX_ASSERTIONS)
  add_link_options(-Wl,-z,relro -Wl,-z,now)
endif()

find_package(Doxygen QUIET)
if (DOXYGEN_FOUND)
  add_custom_target(doc
    COMMAND ${DOXYGEN_EXECUTABLE} ${CMAKE_SOURCE_DIR}/Doxyfile
    WORKING_DIRECTORY ${CMAKE_SOURCE_DIR}
    COMMENT "Generating API documentation with Doxygen" VERBATIM)
endif()

include(GNUInstallDirs)
configure_file(cmake/hypergrid-ai.pc.in ${CMAKE_CURRENT_BINARY_DIR}/hypergrid-ai.pc @ONLY)
install(FILES ${CMAKE_CURRENT_BINARY_DIR}/hypergrid-ai.pc DESTINATION ${CMAKE_INSTALL_LIBDIR}/pkgconfig)

add_executable(hypergrid-multi apps/hypergrid_multi.cpp)
target_link_libraries(hypergrid-multi PRIVATE hypergrid)
install(TARGETS hypergrid-multi RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR})

add_executable(hypergrid-cbs apps/hypergrid_cbs.cpp)
target_link_libraries(hypergrid-cbs PRIVATE hypergrid)
install(TARGETS hypergrid-cbs RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR})

add_executable(hypergrid-verify-multi apps/hypergrid_verify_multi.cpp)
target_link_libraries(hypergrid-verify-multi PRIVATE hypergrid)
install(TARGETS hypergrid-verify-multi RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR})

add_executable(hypergrid-sipp apps/hypergrid_sipp.cpp)
target_link_libraries(hypergrid-sipp PRIVATE hypergrid)
install(TARGETS hypergrid-sipp RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR})

add_executable(hypergrid-bench apps/hypergrid_bench.cpp)
target_link_libraries(hypergrid-bench PRIVATE hypergrid)
install(TARGETS hypergrid-bench RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR})

add_executable(hypergrid-whca apps/hypergrid_whca.cpp)
target_link_libraries(hypergrid-whca PRIVATE hypergrid)
install(TARGETS hypergrid-whca RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR})

option(HYPERGRID_WITH_CUDA "Build optional CUDA demo" OFF)
if (HYPERGRID_WITH_CUDA)
  enable_language(CUDA)
  add_library(hg_cuda_demo STATIC cuda/hg_cuda_demo.cu)
  set_target_properties(hg_cuda_demo PROPERTIES CUDA_SEPARABLE_COMPILATION ON POSITION_INDEPENDENT_CODE ON)
endif()

option(HYPERGRID_OPENMP "Enable OpenMP parallelism where available" OFF)
if(HYPERGRID_OPENMP)
  find_package(OpenMP)
  if(OpenMP_CXX_FOUND)
    target_link_libraries(hypergrid PRIVATE OpenMP::OpenMP_CXX)
  endif()
endif()

add_executable(hypergrid-serve apps/hypergrid_serve.cpp)
target_link_libraries(hypergrid-serve PRIVATE hypergrid)
install(TARGETS hypergrid-serve RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR})

add_executable(hypergrid-lns apps/hypergrid_lns.cpp)
target_link_libraries(hypergrid-lns PRIVATE hypergrid)
install(TARGETS hypergrid-lns RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR})

option(HYPERGRID_CUDA "Enable CUDA GPU tools" OFF)
if(HYPERGRID_CUDA)
  enable_language(CUDA)
  add_library(hg_gpu STATIC src/gpu/heuristics.cu)
  set_target_properties(hg_gpu PROPERTIES POSITION_INDEPENDENT_CODE ON)
  add_executable(hypergrid-gpu-heur apps/hypergrid_gpu_heur.cpp)
  target_link_libraries(hypergrid-gpu-heur PRIVATE hg_gpu)
  install(TARGETS hypergrid-gpu-heur RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR})
endif()

add_executable(hypergrid-render apps/hypergrid_render.cpp)
target_link_libraries(hypergrid-render PRIVATE hypergrid)
install(TARGETS hypergrid-render RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR})

# pkg-config for C API
install(FILES ${CMAKE_SOURCE_DIR}/pkgconfig/hypergridc.pc DESTINATION ${CMAKE_INSTALL_LIBDIR}/pkgconfig)

# CPack binary tarball
include(CPack)
set(CPACK_PACKAGE_NAME "hypergrid-ai")
set(CPACK_PACKAGE_VENDOR "HyperGrid-AI")
set(CPACK_PACKAGE_VERSION "${HYPERGRID_VERSION_STRING}")
set(CPACK_GENERATOR "TGZ;ZIP")

# Export library targets for find_package consumers
install(TARGETS hypergrid hypergridc
        EXPORT HyperGridAITargets
        ARCHIVE DESTINATION ${CMAKE_INSTALL_LIBDIR}
        LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
        RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
        INCLUDES DESTINATION ${CMAKE_INSTALL_INCLUDEDIR})
install(DIRECTORY include/ DESTINATION ${CMAKE_INSTALL_INCLUDEDIR})
install(EXPORT HyperGridAITargets
        FILE HyperGridAITargets.cmake
        NAMESPACE HyperGridAI::
        DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/HyperGridAI)

# Config files
install(FILES cmake/HyperGridAIConfig.cmake cmake/HyperGridAIConfigVersion.cmake
        DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/HyperGridAI)

add_executable(hypergrid-convert apps/hypergrid_convert.cpp)
target_link_libraries(hypergrid-convert PRIVATE hypergrid)
install(TARGETS hypergrid-convert RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR})

option(HYPERGRID_ASAN "Enable AddressSanitizer" OFF)
option(HYPERGRID_UBSAN "Enable UndefinedBehaviorSanitizer" OFF)
option(HYPERGRID_TSAN "Enable ThreadSanitizer" OFF)
option(HYPERGRID_LTO "Enable Link Time Optimization (if supported)" OFF)
function(hg_add_sanitizers target)
  if(HYPERGRID_ASAN)
    target_compile_options(${target} PRIVATE -fsanitize=address -fno-omit-frame-pointer)
    target_link_options(${target} PRIVATE -fsanitize=address -fno-omit-frame-pointer)
  endif()
  if(HYPERGRID_UBSAN)
    target_compile_options(${target} PRIVATE -fsanitize=undefined)
    target_link_options(${target} PRIVATE -fsanitize=undefined)
  endif()
  if(HYPERGRID_TSAN)
    target_compile_options(${target} PRIVATE -fsanitize=thread)
    target_link_options(${target} PRIVATE -fsanitize=thread)
  endif()
endfunction()
if(HYPERGRID_LTO)
  include(CheckIPOSupported)
  check_ipo_supported(RESULT lto_ok OUTPUT lto_err)
  if(lto_ok)
    set_property(TARGET hypergrid PROPERTY INTERPROCEDURAL_OPTIMIZATION TRUE)
  endif()
endif()
# apply sanitizers to executables
foreach(tgt hypergrid-serve hypergrid-cli hypergrid-cbs hypergrid-lns hypergrid-render hypergrid-convert)
  if(TARGET ${tgt})
    hg_add_sanitizers(${tgt})
  endif()
endforeach()

option(HYPERGRID_MPI "Enable MPI distributed tools" OFF)

if(HYPERGRID_CUDA)
  enable_language(CUDA)
  add_library(hg_wave STATIC src/gpu/wavefront.cu)
  set_target_properties(hg_wave PROPERTIES POSITION_INDEPENDENT_CODE ON)
  add_executable(hypergrid-gpu-wave apps/hypergrid_gpu_wave.cpp)
  target_link_libraries(hypergrid-gpu-wave PRIVATE hg_wave)
  install(TARGETS hypergrid-gpu-wave RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR})
endif()

if(HYPERGRID_MPI)
  find_package(MPI REQUIRED)
  add_executable(hypergrid-cbs-mpi apps/hypergrid_cbs_mpi.cpp)
  target_link_libraries(hypergrid-cbs-mpi PRIVATE hypergrid MPI::MPI_CXX)
  install(TARGETS hypergrid-cbs-mpi RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR})
endif()


# --- COMPLETIONS INSTALL ---
if (EXISTS "${CMAKE_SOURCE_DIR}/completions/hypergrid-cli.bash")
  install(FILES completions/hypergrid-cli.bash DESTINATION ${CMAKE_INSTALL_DATADIR}/bash-completion/completions RENAME hypergrid-cli)
endif()
if (EXISTS "${CMAKE_SOURCE_DIR}/completions/hypergrid-serve.bash")
  install(FILES completions/hypergrid-serve.bash DESTINATION ${CMAKE_INSTALL_DATADIR}/bash-completion/completions RENAME hypergrid-serve)
endif()
if (EXISTS "${CMAKE_SOURCE_DIR}/completions/_hypergrid-cli")
  install(FILES completions/_hypergrid-cli DESTINATION ${CMAKE_INSTALL_DATADIR}/zsh/site-functions)
endif()
# Export compile_commands.json (for clangd) if supported
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
# --- END COMPLETIONS INSTALL ---

option(BUILD_SHARED_LIBS "Build shared libraries" ON)
include(CTest)

# Packaging: DEB/RPM/ZIP
set(CPACK_PACKAGE_CONTACT "maintainers@hypergrid.ai")
set(CPACK_DEBIAN_PACKAGE_MAINTAINER "HyperGridAI Maintainers")
include(CPack)

# Optional fuzz targets
add_subdirectory(tests/fuzz)
