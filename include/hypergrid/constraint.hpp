// SPDX-License-Identifier: Apache-2.0
#pragma once
#include "moa.hpp"
#include <optional>

namespace hypergrid {

inline std::optional<ParetoPath> minimize_risk_under_budget(const Grid& g, Hex s, Hex t,
    std::function<int(Hex)> risk_provider, int cost_budget, size_t pareto_limit=64){
  auto P = moa_pareto(g, s, t, risk_provider, 8, pareto_limit);
  std::optional<ParetoPath> best;
  for (auto &pp : P){
    if (pp.bicost.cost <= cost_budget){
      if (!best || pp.bicost.risk < best->bicost.risk) best = pp;
    }
  }
  return best;
}

} // namespace hypergrid
