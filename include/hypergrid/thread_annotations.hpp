#pragma once
#if defined(__clang__)
  #define HG_CAPABILITY(x) __attribute__((capability(x)))
  #define HG_GUARDED_BY(x) __attribute__((guarded_by(x)))
  #define HG_REQUIRES(x) __attribute__((requires_capability(x)))
  #define HG_ACQUIRE(x) __attribute__((acquire_capability(x)))
  #define HG_RELEASE(x) __attribute__((release_capability(x)))
#else
  #define HG_CAPABILITY(x)
  #define HG_GUARDED_BY(x)
  #define HG_REQUIRES(x)
  #define HG_ACQUIRE(x)
  #define HG_RELEASE(x)
#endif
