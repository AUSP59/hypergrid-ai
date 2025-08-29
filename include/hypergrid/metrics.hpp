// SPDX-License-Identifier: Apache-2.0
#pragma once
#include <atomic>
#include <cstdint>
#include <string>
#include <unordered_map>
#include <mutex>
#include <vector>

namespace hypergrid {

struct Counter {
  std::atomic<long long> value{0};
  void inc(long long v=1) noexcept { value.fetch_add(v, std::memory_order_relaxed); }
  long long get() const noexcept { return value.load(std::memory_order_relaxed); }
};

class MetricsRegistry {
  std::unordered_map<std::string, Counter*> counters_;
  std::mutex mu_;
public:
  ~MetricsRegistry(){ for (auto& kv : counters_) delete kv.second; }
  Counter& counter(const std::string& name){
    std::lock_guard<std::mutex> lk(mu_);
    auto it = counters_.find(name);
    if (it!=counters_.end()) return *it->second;
    auto* c = new Counter();
    counters_[name] = c;
    return *c;
  }
  std::vector<std::pair<std::string,long long>> snapshot() const {
    std::vector<std::pair<std::string,long long>> out;
    for (auto& kv : counters_) out.emplace_back(kv.first, kv.second->value.load());
    return out;
  }
};

} // namespace hypergrid
