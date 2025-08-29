// SPDX-License-Identifier: Apache-2.0
#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <sstream>
#include <optional>
#include "hypergrid/hex.hpp"
#include "hypergrid/astar.hpp"
#include "hypergrid/astar_bidir.hpp"
#include "hypergrid/astar_dense.hpp"
#include "hypergrid/bfs.hpp"
#include "hypergrid/rbfs.hpp"
#include "hypergrid/astar_bloom.hpp"
#include "hypergrid/astar_turn.hpp"
#include "hypergrid/theta.hpp"
#include "hypergrid/fringe.hpp"
#include "hypergrid/waypoints.hpp"
#include "hypergrid/td_astar.hpp"
#include "hypergrid/hpa.hpp"
#include "hypergrid/sma.hpp"
#include "hypergrid/dot.hpp"
#include "hypergrid/geojson.hpp"
#include "hypergrid/constraint.hpp"
#include "hypergrid/morph.hpp"
#include "hypergrid/astar_budget.hpp"
#include "hypergrid/smooth.hpp"
#include "hypergrid/astar_custom.hpp"
#include "hypergrid/alt.hpp"
#include "hypergrid/astar_multi.hpp"
#include "hypergrid/logger.hpp"
#include "hypergrid/dijkstra.hpp"
#include "hypergrid/dials.hpp"
#include "hypergrid/ida.hpp"
#include "hypergrid/ksp.hpp"
#include "hypergrid/dstar_lite.hpp"
#include "hypergrid/lpa.hpp"
#include "hypergrid/ara.hpp"
#include "hypergrid/moa.hpp"
#include "hypergrid/pgm_io.hpp"
#include "hypergrid/astar_filter.hpp"
#include "hypergrid/render.hpp"
#include "hypergrid/map_io.hpp"
#include "hypergrid/pgm_io.hpp"
#include "hypergrid/alt_cache.hpp"
#include <iterator>
#include "hypergrid/version.hpp"

using namespace hypergrid;

struct Args {
  int stride=6;
  bool allow_wait=false;
  size_t mem_limit=0;
  int period=0; int time0=0; std::optional<std::string> schedule; int min_clearance=0; bool json_schema=false;
  std::vector<Hex> waypoints; bool ordered=false; std::vector<Hex> avoid; std::optional<std::string> avoid_map;
  std::optional<std::string> dot;
  std::optional<std::string> dump_path;
  int turn_penalty = 0; std::optional<std::string> geojson; std::optional<int> cost_budget; bool minimize_risk=false; int corridor_dilate=0;
  size_t bloom_bits = 0; size_t bloom_hashes = 3;
  std::optional<std::string> risk_map;
  bool moa=false; int pareto_limit=4; std::optional<std::string> corridor;
  std::optional<std::string> replan_updates;
  double epsilon = 1.5; double epsilon_final = 1.0;
  std::optional<std::string> lm_cache;
  int kpaths = 1;
  bool stats = false;
  long time_budget_ms = 0;
  bool smooth = false;
  std::optional<std::string> anytime; // comma-separated weights for anytime sequence
  std::string heuristic = "hex";
  int landmarks = 4;
  std::optional<std::string> goals_file;
  std::optional<std::string> trace_csv;
  bool json = false;
  std::string algorithm = "astar";
  std::optional<std::string> render;
  std::optional<std::string> save;
  std::string save_format = "text";
  double weight = 1.0;
  size_t max_expansions = 0;
  std::optional<std::string> save;
  std::string save_format = "text";
  std::optional<std::string> render;
  bool json = false;
  std::string algorithm = "astar";
  std::string example = "pathfinding";
  std::string map = "examples/map_small.txt";
  std::optional<Hex> start;
  std::optional<Hex> goal;
};

Hex parse_hex_cli(const std::string& s){
  return parse_hex(s);
}

Args parse_args(int argc, char** argv) {
  Args a;
  for (int i=1;i<argc;i++) {
    std::string v = argv[i];
    auto next = [&](const std::string& flag){
      if (i+1>=argc) { std::cerr << "Missing value for "<<flag<<"\n"; std::exit(2); }
      return std::string(argv[++i]);
    };
    if (v=="--example") a.example = next(v);
    else if (v=="--map") a.map = next(v);
    else if (v=="--save") a.save = next(v);
    else if (v=="--format") a.save_format = next(v);
    else if (v=="--landmarks-cache") a.lm_cache = next(v);
    else if (v=="--kpaths") a.kpaths = std::stoi(next(v));
    else if (v=="--stats") a.stats = true;
    else if (v=="--goals-file") a.goals_file = next(v);
    else if (v=="--trace-csv") a.trace_csv = next(v);
    else if (v=="--start") a.start = parse_hex_cli(next(v));
    else if (v=="--goal") a.goal = parse_hex_cli(next(v));
    else if (v=="--render") a.render = next(v);
    else if (v=="--json") a.json = true;
    else if (v=="--algo" || v=="--algorithm") a.algorithm = next(v);
    else if (v=="--version") { std::cout << "HyperGrid-AI " << HYPERGRID_VERSION_STRING << "\n"; std::exit(0);}
    else if (v=="--help" || v=="-h") {
      std::cout << "Usage: hypergrid-cli [--example pathfinding] [--map file] [--start q,r] [--goal q,r]\n";
      std::exit(0);
    }
  }
  return a;
}

#include <chrono>
int main(int argc, char** argv){
  auto __t0 = std::chrono::high_resolution_clock::now(); // __PROFILE_START__
  Args args = parse_args(argc, argv);

  // Load map
  std::ifstream in(args.map, std::ios::binary);
  if (!in) { std::cerr << "Cannot open map: "<<args.map<<"\n"; return 1; }
  std::vector<std::string> lines; std::vector<unsigned char> blob;
  std::string line;
  std::istreambuf_iterator<char> it(in.rdbuf());
  std::string content(it, {});
  if (content.size()>=4 && content[0]=='H' && content[1]=='G' && content[2]=='M' && content[3]=='1'){
    blob.assign(content.begin(), content.end());
  } else if (content.size()>=2 && content[0]=='P' && (content[1]=='2'||content[1]=='5')) {
    std::vector<unsigned char> b(content.begin(), content.end());
    auto img = parse_pgm(b);
    Grid pg = grid_from_pgm(img, 10);
    // Convert to blob via binary save for downstream uniformity
    auto vb = save_map_bin(pg);
    blob = vb;
  } else {
    std::istringstream iss(content);
    while (std::getline(iss, line)) lines.push_back(line);
  }

  Grid g = !blob.empty() ? load_map_bin(blob) : ((lines.size()>0 && lines[0].find("RLE=1")!=std::string::npos) ? load_map_rle_from_lines(lines) : load_map_from_lines(lines));
    // Apply avoid overlays
    // Apply clearance threshold using risk_provider (if set) as SDF-like or fallback 0
    if (args.min_clearance>0){
      std::function<int(Hex)> clearance = risk_provider; // risk_provider higher away from obstacles
      if (args.risk_map){ /* already loaded risk_provider from risk map */ }
      for (int rr=-g.radius; rr<=g.radius; ++rr){ for (int qq=-g.radius; qq<=g.radius; ++qq){ Hex h{qq,rr}; if (!g.contains(h)) continue; int c = clearance(h); if (c < args.min_clearance) { g.at(h).blocked = true; } }}
    }
    if (!a.avoid.empty() || a.avoid_map){
      Grid gg = g; // copy
      for (auto h : a.avoid){ if (gg.contains(h)) { gg.at(h).blocked = true; gg.at(h).terrain_cost = 1; } }
      if (a.avoid_map){
        std::ifstream am(*a.avoid_map, std::ios::binary);
        std::istreambuf_iterator<char> itam(am.rdbuf()); std::string ac(itam, {});
        if (ac.size()>=2 && ac[0]=='P' && (ac[1]=='2'||ac[1]=='5')){
          std::vector<unsigned char> rb(ac.begin(), ac.end()); auto img = parse_pgm(rb); Grid mg = grid_from_pgm(img, 10);
          for (int r=-mg.radius;r<=mg.radius;++r) for (int q=-mg.radius;q<=mg.radius;++q){ Hex h{q,r}; if (!mg.contains(h) || !gg.contains(h)) continue; if (mg.at(h).terrain_cost>1 || !mg.at(h).blocked) { gg.at(h).blocked = true; } }
        } else if (ac.find("\"radius\"")!=std::string::npos){ Grid mg = load_map_json(ac);
          for (int r=-mg.radius;r<=mg.radius;++r) for (int q=-mg.radius;q<=mg.radius;++q){ Hex h{q,r}; if (!mg.contains(h) || !gg.contains(h)) continue; if (mg.at(h).terrain_cost>1 || !mg.at(h).blocked) { gg.at(h).blocked = true; } }
        } else { std::istringstream issa(ac); std::vector<std::string> alines; std::string lx; while(std::getline(issa,lx)) alines.push_back(lx); Grid mg = (alines.size()>0 && alines[0].find("RLE=1")!=std::string::npos)? load_map_rle_from_lines(alines) : load_map_from_lines(alines);
          for (int r=-mg.radius;r<=mg.radius;++r) for (int q=-mg.radius;q<=mg.radius;++q){ Hex h{q,r}; if (!mg.contains(h) || !gg.contains(h)) continue; if (mg.at(h).terrain_cost>1 || !mg.at(h).blocked) { gg.at(h).blocked = true; } }
        }
      }
      g = gg;
    }
    std::function<int(Hex)> risk_provider = [&](Hex){ return 0; };
    if (args.risk_map){
      std::ifstream rin(*args.risk_map, std::ios::binary);
      std::istreambuf_iterator<char> it2(rin.rdbuf()); std::string rc(it2, {});
      if (rc.size()>=2 && rc[0]=='P' && (rc[1]=='2'||rc[1]=='5')){
        std::vector<unsigned char> rb(rc.begin(), rc.end()); auto img = parse_pgm(rb); Grid rg = grid_from_pgm(img, 10);
        if (rg.radius != g.radius) { std::cerr << "risk map radius mismatch\n"; }
        risk_provider = [rg](Hex h) mutable { if (!rg.contains(h)) return 0; return std::max(0, rg.at(h).terrain_cost-1); };
      } else if (rc.find("\"radius\"")!=std::string::npos) {
        Grid rg = load_map_json(rc);
        risk_provider = [rg](Hex h) mutable { if (!rg.contains(h)) return 0; return std::max(0, rg.at(h).terrain_cost-1); };
      } else {
        // Fallback: parse text lines identical to main map
        std::istringstream issr(rc); std::vector<std::string> rlines; std::string lx; while (std::getline(issr, lx)) rlines.push_back(lx);
        Grid rg = (rlines.size()>0 && rlines[0].find("RLE=1")!=std::string::npos) ? load_map_rle_from_lines(rlines) : load_map_from_lines(rlines);
        risk_provider = [rg](Hex h) mutable { if (!rg.contains(h)) return 0; return std::max(0, rg.at(h).terrain_cost-1); };
      }
    }

  if (args.example=="pathfinding") {
    Hex s = args.start.value_or(Hex{0,0});
    Hex t = args.goal.value_or(Hex{g.radius, -g.radius});
    PathResult res; bool used_bidir=false;
if (args.algorithm=="bidir") { auto r = astar_bidir(g, s, t); used_bidir=true; res = {r.path, r.cost, r.found}; }
else if (args.algorithm=="ida") { auto r = ida_star(g, s, t); res = r.res; }
else if (args.algorithm=="lpa") {
  LPAStar L(g, s, t);
  L.compute_shortest_path();
  auto p = L.extract_path();
  if (args.replan_updates){
    std::ifstream uf(*args.replan_updates); std::string ln; while(std::getline(uf, ln)){
      if (ln.empty()) continue; std::istringstream ss(ln); std::string coord, op; ss >> coord >> op;
      auto comma = coord.find(","); int q = std::stoi(coord.substr(0,comma)); int r = std::stoi(coord.substr(comma+1)); Hex h{q,r};
      if (op=="block"||op=="unblock"||op.rfind("cost=",0)==0) { L.apply_update(h, false, 1); }
      L.compute_shortest_path(); auto p2 = L.extract_path(); if (args.json){ std::cout << "{\"found\":"<<(p2.found?"true":"false")<<",\"cost\":"<<p2.cost<<"}\n"; }
    }
  }
  res = p;
}
else if (args.algorithm=="dstar") {
  DStarLite D(g, s, t);
  D.compute_shortest_path();
  auto p = D.extract_path();
  if (args.replan_updates){
    std::ifstream uf(*args.replan_updates);
    std::string ln; while (std::getline(uf, ln)){
      if (ln.empty()) continue; // format: "q,r block|unblock|cost=V"
      std::istringstream ss(ln); std::string coord, op; ss >> coord >> op;
      auto comma = coord.find(","); int q = std::stoi(coord.substr(0,comma)); int r = std::stoi(coord.substr(comma+1));
      Hex h{q,r};
      if (op=="block") { /* external grid should reflect, we only update vertices */ D.apply_update(h, true, 1); }
      else if (op=="unblock") { D.apply_update(h, false, 1); }
      else if (op.rfind("cost=",0)==0) { int c = std::stoi(op.substr(5)); D.apply_update(h, false, c); }
      D.compute_shortest_path(); auto p2 = D.extract_path();
      if (args.json){ std::cout << "{\"found\":"<<(p2.found?"true":"false")<<",\"cost\":"<<p2.cost<<"}\n"; }
    }
  }
  res = p;
}
else if (args.algorithm=="ara") {
  auto A = ara_star(g, s, t, args.epsilon, args.epsilon_final);
  res = A.best;
}
else {
  if (args.heuristic=="alt") {
    LandmarkSet S;
    if (args.lm_cache) {
      S = load_alt_cache_or_empty(g, *args.lm_cache);
    }
    if (S.k()==0) {
      S = build_landmarks(g, args.landmarks);
      if (args.lm_cache) save_alt_cache(g, S, *args.lm_cache);
    }
    auto h = [&](Hex x){ return S.h(x, t); };
    res = astar_custom(g, s, t, h, args.weight, args.max_expansions);
  } else {
    res = astar_weighted(g, s, t, args.weight, args.max_expansions);
  }
}
    if (args.goals_file) {
      std::ifstream gf(*args.goals_file);
      std::vector<Hex> goals; std::string l; while (std::getline(gf,l)) if(!l.empty()) goals.push_back(parse_hex(l));
      auto mres = astar_nearest_goal(g, s, goals, args.weight, args.max_expansions);
      if (!mres.path.found) { if (args.json) { std::cout << "{\"found\":false}\n"; return 0; } std::cout << "No path to any goal\n"; return 0; }
      if (args.json) {
        std::cout << "{\"found\":true,\"cost\":"<<mres.path.cost<<",\"algo\":\"multigoal\",\"goal\":{\"q\":"<<mres.goal_reached.q<<",\"r\":"<<mres.goal_reached.r<<"},\"path\":[";
        for (size_t i=0;i<mres.path.path.size();++i){ auto& h = mres.path.path[i]; std::cout << "{\"q\":"<<h.q<<",\"r\":"<<h.r<<"}"; if (i+1<mres.path.path.size()) std::cout << ","; }
        std::cout << "]}\n";
      } else {
        std::cout << "Path cost: "<<mres.path.cost<<"\n"; std::cout << "Reached goal: "<<to_string(mres.goal_reached)<<"\nPath: ";
        for (auto& h : mres.path.path) std::cout << to_string(h) << " "; std::cout << "\n";
      }
      if (args.render) { render_ppm(g, mres.path.path, *args.render); }
      if (args.save) { if (args.save_format=="bin") { auto v = save_map_bin(g); std::ofstream out(*args.save, std::ios::binary); out.write((const char*)v.data(), (std::streamsize)v.size()); } else if (args.save_format=="rle") { std::ofstream out(*args.save); out << save_map_rle(g);} else if (args.save_format=="json") { std::ofstream out(*args.save); out << save_map_json(g);} else { std::ofstream out(*args.save); out << save_map_text(g);} }
      if (args.trace_csv) { std::ofstream tcsv(*args.trace_csv); tcsv << "idx,q,r\n"; for (size_t i=0;i<mres.path.path.size();++i){ auto h=mres.path.path[i]; tcsv<<i<<","<<h.q<<","<<h.r<<"\n"; } }
      return 0;
    }
    if (args.time_budget_ms>0) {
      auto r = astar_with_time_budget(g, s, t, args.weight, args.time_budget_ms);
      res = r;
    }
    if (args.kpaths>1) {
      auto K = k_shortest_paths(g, s, t, args.kpaths);
      if (K.empty()) { if (args.json) { std::cout << "{\"found\":false}\n"; return 0; } std::cout << "No path\n"; return 0; }
      if (args.json) {
        std::cout << "{\"paths\":[";
        for (size_t i=0;i<K.size();++i){ auto &P = K[i];
          std::cout << "{\\"cost\\":"<<P.cost<<",\\"path\\":[";
          for (size_t j=0;j<P.path.size();++j){ auto h=P.path[j]; std::cout << "{\\"q\\":"<<h.q<<",\\"r\\":"<<h.r<<"}"; if (j+1<P.path.size()) std::cout << ","; }
          std::cout << "]}"; if (i+1<K.size()) std::cout << ",";
        }
        std::cout << "]}\n";
      } else {
        for (size_t i=0;i<K.size();++i){ std::cout << "Path "<<i<<" cost="<<K[i].cost<<"\n"; }
      }
      if (args.render) { render_ppm(g, K[0].path, *args.render); }
      return 0;
    }
    if (args.anytime) {
      // parse weights like "2.0,1.5,1.0"
      std::vector<double> ws; std::stringstream ss(*args.anytime); std::string tok; while(std::getline(ss, tok, ',')) ws.push_back(std::stod(tok));
      PathResult best = res; for (double w : ws){ auto rr = astar_weighted(g, s, t, w, args.max_expansions); if (rr.found && (!best.found || rr.cost < best.cost)) best = rr; }
      res = best;
    }
    if (!res.found) {
      if (args.max_expansions) return 3;
      if (args.json) { std::cout << "{\"found\":false}\n"; return 0; }
      std::cout << "No path found.\n"; return 0;
    }
    if (args.json) {
  std::cout << "{\"found\":true,\"cost\":"<<res.cost<<",\"algo\":\""<<(args.algorithm)<<"\",\"path\":[";
  for (size_t i=0;i<res.path.size();++i){ auto& h = res.path[i]; std::cout << "{\"q\":"<<h.q<<",\"r\":"<<h.r<<"}"; if (i+1<res.path.size()) std::cout << ","; }
  std::cout << "]}\n";
} else {
  std::cout << "Path cost: "<<res.cost<<"\n";
  std::cout << "Path: ";
  for (auto& h : res.path) std::cout << to_string(h) << " ";
  std::cout << "\n";
}
    for (auto& h : res.path) std::cout << to_string(h) << " ";
    std::cout << "\n";
    if (args.smooth && res.found) { res.path = smooth_collinear(res.path); }
    if (args.render) { render_ppm(g, res.path, *args.render); }
    if (args.trace_csv) { std::ofstream tcsv(*args.trace_csv); tcsv << "idx,q,r\n"; for (size_t i=0;i<res.path.size();++i){ auto h=res.path[i]; tcsv<<i<<","<<h.q<<","<<h.r<<"\n"; } }
    if (args.save) {
      if (args.save_format=="bin") {
        auto v = save_map_bin(g); std::ofstream out(*args.save, std::ios::binary); out.write((const char*)v.data(), (std::streamsize)v.size());
      } else {
        std::ofstream out(*args.save);
        if (args.save_format=="rle") out << save_map_rle(g);
        else out << save_map_text(g);
      }
    }
    return 0;\n  }\n
  std::cerr << "Unknown example: "<<args.example<<"\n";
  return 2;
}

// __PROFILE_END__
  auto __t1 = std::chrono::high_resolution_clock::now();
  auto __ms = std::chrono::duration_cast<std::chrono::milliseconds>(__t1-__t0).count();
  (void)__ms; /* available for future logging */
