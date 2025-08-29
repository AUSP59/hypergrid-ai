// SPDX-License-Identifier: Apache-2.0
#pragma once
#include <chrono>
#include <cstdio>
#include <string>
#include <vector>

namespace hypergrid {

enum class LogLevel { Trace, Debug, Info, Warn, Error };

inline const char* level_name(LogLevel l){
  switch(l){
    case LogLevel::Trace: return "trace"; case LogLevel::Debug: return "debug";
    case LogLevel::Info: return "info"; case LogLevel::Warn: return "warn";
    default: return "error";
  }
}

inline void log_json(LogLevel lvl, const std::string& msg){
  using clock=std::chrono::system_clock;
  auto t = std::chrono::duration_cast<std::chrono::milliseconds>(clock::now().time_since_epoch()).count();
  std::fprintf(stdout, "{"t":%lld,"level":"%s","msg":"", (long long)t, level_name(lvl));
  for (char c: msg){ if (c=='"') std::fputc('\', stdout); std::fputc(c, stdout); }
  std::fprintf(stdout, ""}\n"); std::fflush(stdout);
}

} // namespace hypergrid
