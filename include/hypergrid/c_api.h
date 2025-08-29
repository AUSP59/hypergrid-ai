// SPDX-License-Identifier: Apache-2.0
#pragma once
#if defined(_WIN32) || defined(__CYGWIN__)
  #ifdef HYPERGRID_BUILD
    #define HYPERGRID_API __declspec(dllexport)
  #else
    #define HYPERGRID_API __declspec(dllimport)
  #endif
#else
  #define HYPERGRID_API
#endif

#ifdef __cplusplus
extern "C" {
#endif

typedef struct { int q; int r; } hg_hex;
typedef struct hg_grid hg_grid;

typedef struct {
  int found;
  int cost;
  hg_hex* path;
  int path_len;
} hg_path_result;

HYPERGRID_API hg_grid* hg_make_uniform_grid(int radius, int terrain_cost);
HYPERGRID_API void     hg_free_grid(hg_grid* g);
HYPERGRID_API int      hg_set_cell(hg_grid* g, int q, int r, int cost, int blocked);
HYPERGRID_API hg_path_result hg_astar(hg_grid* g, hg_hex start, hg_hex goal);
HYPERGRID_API void     hg_free_path_result(hg_path_result* r);

#ifdef __cplusplus
}
#endif

#ifdef __cplusplus
extern "C" {
#endif
const char* hg_version_string();
#ifdef __cplusplus
}
#endif
