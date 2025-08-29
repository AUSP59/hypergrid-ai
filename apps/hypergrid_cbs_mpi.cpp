\
// SPDX-License-Identifier: Apache-2.0
#include <mpi.h>
#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <string>
#include <limits>
#include "hypergrid/map_io.hpp"
#include "hypergrid/cbs.hpp"

using namespace hypergrid;

static std::string slurp(const std::string& p){
  std::ifstream f(p, std::ios::binary); if(!f) throw std::runtime_error("cannot open "+p);
  return std::string((std::istreambuf_iterator<char>(f)), {});
}

int main(int argc, char** argv){
  MPI_Init(&argc, &argv);
  int rank=0, size=1; MPI_Comm_rank(MPI_COMM_WORLD, &rank); MPI_Comm_size(MPI_COMM_WORLD, &size);
  if (argc<3){ if(rank==0) std::cerr<<"Usage: mpirun -n N hypergrid-cbs-mpi <map.txt> <agents.json>\n"; MPI_Finalize(); return rank==0?2:0; }
  std::string mapc = slurp(argv[1]);
  std::string agents = slurp(argv[2]);

  // basic parse
  Grid g; { std::istringstream iss(mapc); std::vector<std::string> lines; std::string l; while(std::getline(iss,l)) lines.push_back(l); g = (!lines.empty() && lines[0].find("RLE=1")!=std::string::npos)? load_map_rle_from_lines(lines): load_map_from_lines(lines); }
  std::vector<Agent> A; size_t pos=0; while(true){ auto s = agents.find("\"start\"", pos); if (s==std::string::npos) break; auto q1 = agents.find("\"q\"", s); auto c1=agents.find(":", q1); auto comma1=agents.find(",", c1); int sq=std::atoi(agents.substr(c1+1, comma1-c1-1).c_str()); auto r1=agents.find("\"r\"", comma1); auto c2=agents.find(":", r1); auto close1=agents.find("}", c2); int sr=std::atoi(agents.substr(c2+1, close1-c2-1).c_str()); auto g1=agents.find("\"goal\"", close1); auto q2=agents.find("\"q\"", g1); auto cq2=agents.find(":", q2); auto comma2=agents.find(",", cq2); int gq=std::atoi(agents.substr(cq2+1, comma2-cq2-1).c_str()); auto r2=agents.find("\"r\"", comma2); auto cr2=agents.find(":", r2); auto close2=agents.find("}", cr2); int gr=std::atoi(agents.substr(cr2+1, close2-cr2-1).c_str()); A.push_back(Agent{Hex{sq,sr}, Hex{gq,gr}}); pos=close2; }

  // Each rank tries a different heuristic/weight combo
  std::vector<CBSHeuristic> H = {CBSHeuristic::CardinalityFirst, CBSHeuristic::FirstConflict, CBSHeuristic::MaxDelta};
  int hidx = rank % (int)H.size();
  double weight = 1.0 + 0.1 * (rank / (int)H.size()); // ECBS weight sweep
  auto R = cbs_solve(g, A, 0, true, CBSObjective::SumOfCosts, H[hidx], true, 20000, weight);

  // Reduce to best solution by cost (only found ones)
  struct { int cost; int rank; } in{ R.found? R.cost : std::numeric_limits<int>::max(), rank }, out{};
  MPI_Allreduce(&in, &out, 1, MPI_2INT, MPI_MINLOC, MPI_COMM_WORLD);
  if (rank==out.rank){
    std::cout<<"found="<<R.found<<" cost="<<R.cost<<" nodes="<<R.nodes_expanded<<" weight="<<weight<<" heuristic="<<hidx<<"\n";
  }
  MPI_Finalize();
  return 0;
}
