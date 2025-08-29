#pragma once
#include <chrono>
#include <cstdint>
#include <functional>
#include <iostream>
#include <string>
#include <vector>

namespace hypergrid::bench {
struct Result { std::string name; double ns_per_op; std::uint64_t iters; };

inline Result run(const std::string& name, std::uint64_t iters, const std::function<void()>& fn) {
  using clock = std::chrono::steady_clock;
  auto start = clock::now();
  for (std::uint64_t i=0; i<iters; ++i) fn();
  auto end = clock::now();
  double ns = std::chrono::duration<double, std::nano>(end - start).count();
  return {name, ns / static_cast<double>(iters), iters};
}

inline void print_csv(const std::vector<Result>& rows) {
  std::cout << "name,ns_per_op,iters\n";
  for (auto& r: rows) std::cout << r.name << "," << r.ns_per_op << "," << r.iters << "\n";
}
} // namespace hypergrid::bench
