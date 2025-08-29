#include <hypergrid/bench.hpp>
#include <vector>
int main() {
  using namespace hypergrid::bench;
  std::vector<Result> rows;
  rows.push_back(run("push_back", 100000, []{
    static std::vector<int> v; v.push_back(1); if (v.size()>1000) v.clear();
  }));
  print_csv(rows);
  return 0;
}
