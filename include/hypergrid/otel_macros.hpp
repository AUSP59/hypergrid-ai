#pragma once
// Header-only no-op OTEL macros. If you define HG_USE_OTEL and include the proper OTEL headers
// in your application, you can redirect these macros to real spans/metrics.
#ifdef HG_USE_OTEL
  #include <chrono>
  #define HG_TRACE(name) auto _hg_span = ::std::make_pair(name, ::std::chrono::steady_clock::now())
  #define HG_TRACE_END() do { (void)_hg_span; } while(0)
  #define HG_EVENT(k,v) do { (void)(k); (void)(v); } while(0)
#else
  #define HG_TRACE(name) do { (void)(name); } while(0)
  #define HG_TRACE_END() do {} while(0)
  #define HG_EVENT(k,v) do { (void)(k); (void)(v); } while(0)
#endif
