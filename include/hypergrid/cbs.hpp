\
// SPDX-License-Identifier: Apache-2.0
#pragma once
#include "hex.hpp"
#include "map_io.hpp"
#include "thread_pool.hpp"
#include <vector>
#include <queue>
#include <unordered_map>
#include <unordered_set>
#include <set>
#include <limits>

namespace hypergrid {

struct LowLevelCache {
  std::unordered_map<size_t, TimedPath> map;
  static inline void hash_combine(size_t& seed, size_t v){ seed ^= v + 0x9e3779b97f4a7c15ULL + (seed<<6) + (seed>>2); }
  static size_t hash_constraints(const Constraints& C){
    size_t h = 1469598103934665603ull;
    // Vertex
    std::vector<VertexKey> v(C.V.begin(), C.V.end());
    std::sort(v.begin(), v.end(), [](auto a, auto b){ if (a.t!=b.t) return a.t<b.t; if (a.q!=b.q) return a.q<b.q; return a.r<b.r; });
    for (auto x: v){ hash_combine(h, std::hash<long long>{}(((long long)x.q<<32) ^ ((long long)x.r<<16) ^ (long long)x.t)); }
    // Edge
    std::vector<EdgeKey> e(C.E.begin(), C.E.end());
    std::sort(e.begin(), e.end(), [](auto a, auto b){ if (a.t!=b.t) return a.t<b.t; if (a.uq!=b.uq) return a.uq<b.uq; if (a.ur!=b.ur) return a.ur<b.ur; if (a.vq!=b.vq) return a.vq<b.vq; return a.vr<b.vr; });
    for (auto x: e){
      size_t k = ((size_t)x.uq<<48) ^ ((size_t)x.ur<<36) ^ ((size_t)x.vq<<24) ^ ((size_t)x.vr<<12) ^ (size_t)x.t;
      hash_combine(h, k);
    }
    return h;
  }
  inline bool get(int agent, const Constraints& C, TimedPath& out) const {
    size_t k = ((size_t)agent<<1) ^ hash_constraints(C);
    auto it = map.find(k);
    if (it==map.end()) return false;
    out = it->second; return true;
  }
  inline void put(int agent, const Constraints& C, const TimedPath& tp){
    size_t k = ((size_t)agent<<1) ^ hash_constraints(C);
    map[k] = tp;
  }
};


enum class CBSHeuristic { FirstConflict, MaxDelta, CardinalityFirst };

enum class CBSObjective { SumOfCosts, Makespan };

struct VertexKey { int q; int r; int t; };
struct EdgeKey { int uq; int ur; int vq; int vr; int t; };

struct VertexKeyHash {
  size_t operator()(VertexKey const& k) const noexcept {
    return std::hash<long long>{}(((long long)k.q<<40) ^ ((long long)k.r<<20) ^ (long long)k.t);
  }
};
struct VertexKeyEq {
  bool operator()(VertexKey const& a, VertexKey const& b) const noexcept {
    return a.q==b.q && a.r==b.r && a.t==b.t;
  }
};
struct EdgeKeyHash {
  size_t operator()(EdgeKey const& k) const noexcept {
    long long v = ((long long)k.uq<<48) ^ ((long long)k.ur<<32) ^ ((long long)k.vq<<16) ^ (long long)k.vr;
    return std::hash<long long>{}( (v<<5) ^ (long long)k.t );
  }
};
struct EdgeKeyEq {
  bool operator()(EdgeKey const& a, EdgeKey const& b) const noexcept {
    return a.uq==b.uq && a.ur==b.ur && a.vq==b.vq && a.vr==b.vr && a.t==b.t;
  }
};

struct Constraints {
  std::unordered_set<VertexKey,VertexKeyHash,VertexKeyEq> V;
  std::unordered_set<EdgeKey,EdgeKeyHash,EdgeKeyEq> E;
};

struct TimedStep { Hex h; int t; };
struct TimedPath { std::vector<TimedStep> steps; int cost=0; bool found=false; };

inline TimedPath plan_td_with_constraints(const Grid& g, Hex s, Hex tgoal, int t0, const Constraints& C, bool allow_wait){
  TimedPath out; out.found=false; out.cost=0;
  if (!g.contains(s) || !g.contains(tgoal) || g.at(s).blocked || g.at(tgoal).blocked) return out;
  struct State { Hex h; int t; };
  struct Node { State s; int g; int f; };
  auto cmp = [](const Node& a, const Node& b){ return (a.f > b.f) || (a.f==b.f && (a.g > b.g)); };
  std::priority_queue<Node, std::vector<Node>, decltype(cmp)> open(cmp);
  struct StateHash {
    size_t operator()(State const& s) const noexcept {
      return std::hash<long long>{}(((long long)s.h.q<<32) ^ ((long long)s.h.r<<16) ^ (long long)s.t);
    }
  };
  struct StateEq { bool operator()(State const& a, State const& b) const noexcept { return a.h.q==b.h.q && a.h.r==b.h.r && a.t==b.t; } };
  std::unordered_map<State,int,StateHash,StateEq> gscore;
  std::unordered_map<State,State,StateHash,StateEq> parent;
  auto hfun = [&](Hex x){ return hex_distance(x, tgoal); }; // unit-time heuristic
  State S{s, t0};
  // Check start vertex constraint
  if (C.V.count(VertexKey{s.q,s.r,t0})) return out;
  gscore[S]=0; parent[S]=S; open.push(Node{S, 0, hfun(s)});
  while(!open.empty()){
    CBSNode cur;
    if (ecbs_w<=1.0){
      cur = open.top(); open.pop();
    } else {
      // ECBS focal: gather candidates with cost <= w * best.cost and pick minimal (lb) to diversify
      CBSNode best = open.top();
      std::vector<CBSNode> pool;
      while(!open.empty() && (open.top().cost <= (int)(ecbs_w * best.cost))){
        pool.push_back(open.top()); open.pop();
      }
      // choose node in pool with minimal (cost+lb) then oldest id for determinism
      int bi = 0; long long bkey = (long long)pool[0].cost + pool[0].lb; long long bid = pool[0].id;
      for (int i=1;i<(int)pool.size();++i){
        long long key = (long long)pool[i].cost + pool[i].lb;
        if (key < bkey || (key==bkey && pool[i].id < bid)){ bi=i; bkey=key; bid=pool[i].id; }
      }
      cur = pool[bi];
      // return the rest to the open
      for (int i=0;i<(int)pool.size();++i){ if (i==bi) continue; open.push(pool[i]); }
    } /*ORION_FOCAL*/
    Node cur = open.top(); open.pop();
    if (cur.s.h == tgoal){
      // reconstruct timed path
      std::vector<TimedStep> steps; int tt = t0 + gscore[cur.s];
      State st = cur.s;
      steps.push_back(TimedStep{st.h, t0 + gscore[st]});
      while(!(st.h==parent[st].h && st.t==parent[st].t)){
        st = parent[st];
        steps.push_back(TimedStep{st.h, t0 + gscore[st]});
      }
      std::reverse(steps.begin(), steps.end());
      out.found=true; out.cost=gscore[cur.s]; out.steps = std::move(steps);
      return out;
    }
    // expand neighbors
    // moves
    for (auto n : neighbors(cur.s.h)){
      if (!g.contains(n) || g.at(n).blocked) continue;
      int step = g.at(n).terrain_cost;
      int tnext = cur.s.t + step;
      // vertex constraint at arrival
      if (C.V.count(VertexKey{n.q,n.r,tnext})) continue;
      // edge constraint (cur.h -> n) arriving at tnext
      if (C.E.count(EdgeKey{cur.s.h.q,cur.s.h.r,n.q,n.r,tnext})) continue;
      // also disallow staying blocked intermediary if step>1: we approximate by checking arrival only
      int ng = gscore[cur.s] + step;
      State Ns{n, tnext};
      auto it = gscore.find(Ns);
      if (it==gscore.end() || ng < it->second){
        gscore[Ns]=ng; parent[Ns]=cur.s; int f=ng + hfun(n);
        open.push(Node{Ns, ng, f});
      }
    }
    // wait
    if (allow_wait){
      Hex n = cur.s.h; int tnext = cur.s.t + 1;
      if (!C.V.count(VertexKey{n.q,n.r,tnext})){
        int ng = gscore[cur.s] + 1;
        State Ns{n, tnext}; auto it = gscore.find(Ns);
        if (it==gscore.end() || ng < it->second){
          gscore[Ns]=ng; parent[Ns]=cur.s; int f=ng + hfun(n);
          open.push(Node{Ns, ng, f});
        }
      }
    }
  }
  return out;
}

struct Agent { Hex s; Hex g; };

struct Conflict {
  // if edge conflict: u1->v1 vs u2->v2 at time t
  bool edge=false;
  int a=0, b=0; // agent indices
  int t=0;
  Hex ha, hb;       // vertex conflict at this hex
  Hex ua, va, ub, vb; // edge conflict endpoints
};

inline bool detect_conflict(const std::vector<TimedPath>& P, Conflict& out){
  // Build maps: for each agent, arrival times at nodes
  int A = (int)P.size();
  // Vertex conflicts
  for (int i=0;i<A;i++){
    for (int j=i+1;j<A;j++){
      size_t pi = P[i].steps.size(), pj = P[j].steps.size();
      size_t ii=0, jj=0;
      while (ii<pi && jj<pj){
        auto si = P[i].steps[ii];
        auto sj = P[j].steps[jj];
        if (si.t == sj.t){
          if (si.h.q==sj.h.q && si.h.r==sj.h.r){
            out.edge=false; out.a=i; out.b=j; out.t=si.t; out.ha=si.h; out.hb=sj.h; return true;
          }
          ++ii; ++jj;
        } else if (si.t < sj.t) ++ii; else ++jj;
      }
    }
  }
  // Edge conflicts: (u->v) swaps at same timestamps
  for (int i=0;i<A;i++){
    for (int j=i+1;j<A;j++){
      auto &Si = P[i].steps; auto &Sj=P[j].steps;
      for (size_t ii=1; ii<Si.size(); ++ii){
        for (size_t jj=1; jj<Sj.size(); ++jj){
          auto ui = Si[ii-1], vi = Si[ii];
          auto uj = Sj[jj-1], vj = Sj[jj];
          if (ui.t==uj.t && vi.t==vj.t &&
              ui.h.q==vj.h.q && ui.h.r==vj.h.r &&
              vi.h.q==uj.h.q && vi.h.r==uj.h.r){
            out.edge=true; out.a=i; out.b=j; out.t=vi.t;
            out.ua=ui.h; out.va=vi.h; out.ub=uj.h; out.vb=vj.h;
            return true;
          }
        }
      }
    }
  }
  return false;
}

inline int compute_obj_cost(const std::vector<TimedPath>& P, CBSObjective obj){
  if (obj == CBSObjective::SumOfCosts){ int s=0; for (auto &p:P) s+=p.cost; return s; }
  int ms=0; for (auto &p:P) if (p.cost>ms) ms=p.cost; return ms;
}

inline void extend_to_makespan(std::vector<TimedPath>& paths, int t0){
  int ms=0; for (auto &p: paths) if (p.cost>ms) ms=p.cost;
  for (auto &p: paths){
    if (!p.found || p.steps.empty()) continue;
    int end_t = t0 + p.cost;
    auto goal = p.steps.back().h;
    // extend steps by waiting at goal to reach makespan
    while (end_t < t0 + ms){
      end_t += 1;
      p.steps.push_back(TimedStep{goal, end_t});
    }
  }
}

inline std::vector<int> baseline_costs(const Grid& g, const std::vector<Agent>& A){
  std::vector<int> b; b.reserve(A.size());
  for (auto &ag : A){
    auto pr = astar(g, ag.s, ag.g);
    b.push_back(pr.found? pr.cost : 1e9);
  }
  return b;
}

struct CBSResult {
  std::vector<TimedPath> paths;
  bool found=false;
  int cost=0;
  int nodes_expanded=0;
};

struct CBSNode {
  int lb=0; // high-level lower bound (heuristic)
  std::vector<Constraints> cons; // per-agent constraints
  std::vector<TimedPath> paths;
  int cost=0;
  int id=0;
  bool operator<(CBSNode const& other) const { return (cost+lb) > (other.cost+other.lb); } // min-heap emulation
};

inline CBSResult cbs_solve(const Grid& g, const std::vector<Agent>& agents, int t0, bool allow_wait, CBSObjective objective=CBSObjective::SumOfCosts, CBSHeuristic heuristic=CBSHeuristic::CardinalityFirst, bool use_lower_bound=true, int max_nodes=10000, unsigned workers=0){
  CBSResult R; R.found=false; R.cost=0; R.nodes_expanded=0;
  ThreadPool pool(workers);
  int A = (int)agents.size();
  if (A==0) { R.found=true; return R; }
  auto plan_all = [&](std::vector<Constraints>& cons, std::vector<TimedPath>& out_paths)->bool{
    out_paths.resize(A);
    std::vector<std::future<TimedPath>> futs; futs.reserve(A);
    for (int i=0;i<A;i++){
      futs.emplace_back(pool.submit([&,i]{ return plan_td_with_constraints(g, agents[i].s, agents[i].g, t0, cons[i], allow_wait); }));
    }
    for (int i=0;i<A;i++){ out_paths[i] = futs[i].get(); if (!out_paths[i].found) return false; }
    return true;
  };
  std::priority_queue<CBSNode> open;
  int nid=0;
  CBSNode root; root.cons.resize(A);
  LowLevelCache cache;
  std::vector<int> base = baseline_costs(g, agents);
  if (!plan_all(root.cons, root.paths)) return R;
  root.cost = compute_obj_cost(root.paths, objective);
  if (use_lower_bound){
    if (objective==CBSObjective::SumOfCosts){ int s=0; for (size_t i=0;i<base.size();++i) s += base[i]; root.lb = std::max(0, s - root.cost); }
    else { int ms=0; for (auto b: base) if (b<1e9 && b>ms) ms=b; root.lb = std::max(0, ms - root.cost); }
  }
  root.id = nid++; open.push(root);

  while(!open.empty() && R.nodes_expanded < max_nodes){
    CBSNode cur = open.top(); open.pop();
    R.nodes_expanded++;
    Conflict cf;
    if (!select_conflict(g, agents, cur, heuristic, cf, allow_wait)){
      R.found=true; R.paths=cur.paths; R.cost=cur.cost; return R;
    }
    // split
    // child 1: add constraint to agent a
    for (int z=0; z<2; ++z){
      int agent = (z==0? cf.a : cf.b);
      CBSNode ch; ch.cons = cur.cons; ch.paths = cur.paths; ch.cost=0; ch.id=nid++;
      if (cf.edge){
        ch.cons[agent].E.insert(EdgeKey{ (z==0? cf.ua.q:cf.ub.q),(z==0? cf.ua.r:cf.ub.r),
                                         (z==0? cf.va.q:cf.vb.q),(z==0? cf.va.r:cf.vb.r), cf.t });
      } else {
        ch.cons[agent].V.insert(VertexKey{ cf.ha.q, cf.ha.r, cf.t });
      }
      // replan agent
      ch.paths[agent] = plan_td_with_constraints(g, agents[agent].s, agents[agent].g, t0, ch.cons[agent], allow_wait);
      if (!ch.paths[agent].found) continue;
      // recompute total cost
      ch.cost = compute_obj_cost(ch.paths, objective);
      if (use_lower_bound){ if (objective==CBSObjective::SumOfCosts){ int s=0; for (auto b: base) s+=b; ch.lb = std::max(0, s - ch.cost);} else { int ms=0; for (auto b: base) if (b<1e9 && b>ms) ms=b; ch.lb = std::max(0, ms - ch.cost);} } open.push(ch);
    }
  }
  return R;
}

} // namespace hypergrid

inline bool select_conflict(const Grid& g, const std::vector<Agent>& agents, const CBSNode& node, CBSHeuristic heu, Conflict& chosen, bool allow_wait){
  // Try all conflicts and pick based on heuristic
  // First, enumerate all conflicts
  std::vector<Conflict> all;
  Conflict tmp;
  // Collect vertex conflicts
  for (int i=0;i<(int)node.paths.size();++i){
    for (int j=i+1;j<(int)node.paths.size();++j){
      size_t pi=node.paths[i].steps.size(), pj=node.paths[j].steps.size();
      size_t ii=0, jj=0;
      while (ii<pi && jj<pj){
        auto si=node.paths[i].steps[ii]; auto sj=node.paths[j].steps[jj];
        if (si.t==sj.t){
          if (si.h.q==sj.h.q && si.h.r==sj.h.r){ Conflict c; c.edge=false; c.a=i; c.b=j; c.t=si.t; c.ha=si.h; c.hb=sj.h; all.push_back(c); }
          ++ii; ++jj;
        } else if (si.t<sj.t) ++ii; else ++jj;
      }
    }
  }
  // Edge conflicts
  for (int i=0;i<(int)node.paths.size();++i){
    for (int j=i+1;j<(int)node.paths.size();++j++){
      auto &Si=node.paths[i].steps; auto &Sj=node.paths[j].steps;
      for (size_t ii=1;ii<Si.size();++ii){
        for (size_t jj=1;jj<Sj.size();++jj){
          auto ui=Si[ii-1], vi=Si[ii];
          auto uj=Sj[jj-1], vj=Sj[jj];
          if (ui.t==uj.t && vi.t==vj.t &&
              ui.h.q==vj.h.q && ui.h.r==vj.h.r &&
              vi.h.q==uj.h.q && vi.h.r==uj.h.r){
            Conflict c; c.edge=true; c.a=i; c.b=j; c.t=vi.t; c.ua=ui.h; c.va=vi.h; c.ub=uj.h; c.vb=vj.h; all.push_back(c);
          }
        }
      }
    }
  }
  if (all.empty()) return false;
  if (heu == CBSHeuristic::FirstConflict){ chosen = all[0]; return true; }
  // For each conflict, compute delta cost of replanning one side with the corresponding constraint
  auto delta = [&](const Conflict& c, int who)->int{
    Constraints C = node.cons[who];
    if (c.edge){
      if (who==c.a) C.E.insert(EdgeKey{c.ua.q,c.ua.r,c.va.q,c.va.r,c.t});
      else          C.E.insert(EdgeKey{c.ub.q,c.ub.r,c.vb.q,c.vb.r,c.t});
    } else {
      C.V.insert(VertexKey{c.ha.q,c.ha.r,c.t});
    }
    auto tp = plan_td_with_constraints(g, agents[who].s, agents[who].g, /*t0=*/0, C, allow_wait);
    if (!tp.found) return 1e9; // infeasible -> cardinal
    return tp.cost - node.paths[who].cost;
  };
  int best_i=0; int best_score=-1; bool has_card=false;
  for (int i=0;i<(int)all.size();++i){
    int dA = delta(all[i], all[i].a);
    int dB = delta(all[i], all[i].b);
    bool card = (dA>=1e9 || dB>=1e9);
    int score = dA + dB;
    if (heu == CBSHeuristic::CardinalityFirst){
      if (card && !has_card){ has_card=true; best_i=i; best_score=score; }
      else if (card && score>best_score){ best_i=i; best_score=score; }
      else if (!has_card && score>best_score){ best_i=i; best_score=score; }
    } else { // MaxDelta
      if (score>best_score){ best_i=i; best_score=score; }
    }
  }
  chosen = all[best_i];
  return true;
}
