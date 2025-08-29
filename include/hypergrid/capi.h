#ifndef HYPERGRID_CAPI_H
#define HYPERGRID_CAPI_H
#ifdef __cplusplus
extern "C" {
#endif
#if defined _WIN32 || defined __CYGWIN__
  #ifdef BUILDING_HYPERGRID
    #define HYPERGRID_API __declspec(dllexport)
  #else
    #define HYPERGRID_API __declspec(dllimport)
  #endif
#else
  #define HYPERGRID_API __attribute__ ((visibility ("default")))
#endif

// Returns a null-terminated version string (owned by library; do not free).
HYPERGRID_API const char* hypergrid_version_c(void);

#ifdef __cplusplus
}
#endif
#endif // HYPERGRID_CAPI_H
