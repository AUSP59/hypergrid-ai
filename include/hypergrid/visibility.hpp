#pragma once
#if defined(_WIN32) || defined(_WIN64)
  #if defined(HG_BUILDING_DLL)
    #define HG_API __declspec(dllexport)
  #else
    #define HG_API __declspec(dllimport)
  #endif
#else
  #define HG_API __attribute__((visibility("default")))
#endif

#if defined(__GNUC__) || defined(__clang__)
  #define HG_DEPRECATED(msg) __attribute__((deprecated(msg)))
#elif defined(_MSC_VER)
  #define HG_DEPRECATED(msg) __declspec(deprecated(msg))
#else
  #define HG_DEPRECATED(msg)
#endif
