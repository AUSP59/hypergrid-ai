// SPDX-License-Identifier: Apache-2.0

      else if (method=="GET" && path=="/schemas"){
        // list JSONSchemas in /schemas
        std::string lst="[";
        const char* dir = "schemas";
        #ifdef _WIN32
        _finddata_t data; intptr_t h = _findfirst("schemas\\*.json", &data);
        if (h!=-1){ int first=1; do{ if(!first) lst += ","; first=0; lst += "\""; lst += data.name; lst += "\""; } while(_findnext(h,&data)==0); _findclose(h); }
        #else
        DIR* d = opendir(dir);
        if (d){ struct dirent* e; int first=1; while((e=readdir(d))){ std::string n=e->d_name; if(n.size()>5 && n.substr(n.size()-5)==".json"){ if(!first) lst+=","; first=0; lst+="\""+n+"\""; } } closedir(d); }
        #endif
        lst+="]";
        reply_json("{\"schemas\":"+lst+"}");
      } else if (method=="GET" && path.rfind("/schema/",0)==0){
        std::string name = path.substr(std::string("/schema/").size());
        if (name.find("..")!=std::string::npos){ reply_json("{\"error\":\"bad name\"}"); }
        else {
          std::string p = std::string("schemas/") + name;
          FILE* f = fopen(p.c_str(), "rb");
          if (!f){ auto r=http_json(404, "{\"error\":\"not found\"}"); send(c, r.c_str(), (int)r.size(), 0); closesock(c); }
          else { fseek(f,0,SEEK_END); long sz=ftell(f); fseek(f,0,SEEK_SET); std::string buf; buf.resize(sz); fread(&buf[0],1,sz,f); fclose(f); auto r=http_json(200, buf); send(c, r.c_str(), (int)r.size(), 0); closesock(c); }
        }
      }
\
// SPDX-License-Identifier: Apache-2.0
#include <string>
#include <vector>
#include <thread>
#include <mutex>
#include <unordered_map>
#include <atomic>
#include <sstream>
#include <iostream>
#include <cstring>
#include <cstdlib>
#include <chrono>

#ifdef _WIN32
  #include <winsock2.h>
  #include <ws2tcpip.h>
  #pragma comment(lib, "Ws2_32.lib")
  using socklen_t = int;
#else
  #include <sys/types.h>
  #include <sys/socket.h>
  #include <netinet/in.h>
  #include <arpa/inet.h>
  #include <dirent.h>
  #include <unistd.h>
  #define INVALID_SOCKET (-1)
  #define SOCKET_ERROR   (-1)
  using SOCKET = int;
#endif

#include "hypergrid/version.hpp"
#include "hypergrid/map_io.hpp"
#include "hypergrid/pgm_io.hpp"
#include "hypergrid/astar.hpp"
#include "hypergrid/cbs.hpp"
#include "hypergrid/verify_multi.hpp"
#include "hypergrid/verify_multi.hpp"

using namespace hypergrid;

static void closesock(SOCKET s){
#ifdef _WIN32
  closesocket(s);
#else
  close(s);
#endif
}

static std::string http_json(int code, const std::string& body){
  std::ostringstream os;
  os << "HTTP/1.1 " << code << " OK\r\n"
     << "Content-Type: application/json\r\n"
     << "Content-Length: " << body.size() << "\r\n"
     << "Connection: close\r\n\r\n"
     << body;
  return os.str();
}

static std::string read_all(SOCKET c){
  const size_t MAX_REQ = 1<<20; // 1 MiB
  std::string data; char buf[4096];
  
for(;;){
    sockaddr_in caddr{}; socklen_t clen=sizeof(caddr);
    SOCKET c = accept(s, (sockaddr*)&caddr, &clen);
    if (c==INVALID_SOCKET) continue;
    REQ++;
    // concurrency cap
    int maxConc = 64;
    if (const char* env = std::getenv("HYPERGRID_MAX_CONC")) { maxConc = std::atoi(env); if (maxConc<=0) maxConc=1; }
    if (INFLIGHT.load() >= maxConc){
      std::string r = "HTTP/1.1 429 Too Many Requests\r\nContent-Length: 0\r\nConnection: close\r\n\r\n";
      send(c, r.c_str(), (int)r.size(), 0); closesock(c); continue;
    }
    INFLIGHT++;
    std::thread([c,caddr](){
      auto __t0 = std::chrono::steady_clock::now();
      long long rid = ++REQ_ID; std::string req_id = std::to_string(rid);
      auto guard = std::unique_ptr<void, void(*)(void*)>((void*)1, [](void*){ INFLIGHT--; });
      // derive client ip
      char ipbuf[64]; ipbuf[0]='\0';
      #ifdef _WIN32
        DWORD ip = caddr.sin_addr.S_un.S_addr; unsigned char b1=((ip>>0)&0xff),b2=((ip>>8)&0xff),b3=((ip>>16)&0xff),b4=((ip>>24)&0xff);
        sprintf(ipbuf,"%u.%u.%u.%u",(unsigned)b1,(unsigned)b2,(unsigned)b3,(unsigned)b4);
      #else
        inet_ntop(AF_INET, &caddr.sin_addr, ipbuf, sizeof(ipbuf));
      #endif
      std::string client = ipbuf[0]? std::string(ipbuf) : std::string("0.0.0.0");
      // rate limit
      bool allowed=true;
      {
        std::lock_guard<std::mutex> lk(RL_M);
        auto& b = RL[client];
        auto now = std::chrono::steady_clock::now();
        double dt = std::chrono::duration<double>(now - b.last).count();
        b.last = now;
        b.tokens = std::min(b.burst, b.tokens + dt * b.rate);
        if (b.tokens >= 1.0) b.tokens -= 1.0; else allowed=false;
      }
      if (!allowed){
        std::string r = "HTTP/1.1 429 Too Many Requests\r\nContent-Length: 0\r\nConnection: close\r\n\r\n";
        send(c, r.c_str(), (int)r.size(), 0); closesock(c); return;
      }
      std::string req = read_all(c);
      // CORS preflight
      if (req.rfind("OPTIONS ",0)==0){
        std::string r = "HTTP/1.1 204 No Content\r\nAccess-Control-Allow-Origin: *\r\nAccess-Control-Allow-Headers: Content-Type\r\nAccess-Control-Allow-Methods: GET,POST,OPTIONS\r\nContent-Length: 0\r\nConnection: close\r\n\r\n";
        send(c, r.c_str(), (int)r.size(), 0); closesock(c); return;
      }
      // process (existing logic moved into a function-like block)
      try{
        auto sp = req.find(' ');
        auto sp2 = req.find(' ', sp+1);
        std::string method = req.substr(0, sp);
        /* v1 prefix */ if (path.rfind("/v1/",0)==0) path = path.substr(3);
        std::string path = req.substr(sp+1, sp2-(sp+1));
        std::string body = body_of(req);
        auto reply_400 = [&](){ auto r=http_json(400, "{\"error\":\"bad request\"}"); send(c, r.c_str(), (int)r.size(), 0); closesock(c); };
        auto get_cors_origin = [&]()->std::string{
  const char* o = std::getenv("HYPERGRID_CORS");
  if (!o||!o[0]) return "*";
  return std::string(o);
};
auto reply_json = [&](const std::string& js){
  auto r=http_json(200, js);
  std::string cors = get_cors_origin();
  r.insert(r.find("\r\n\r\n"), "\r\nAccess-Control-Allow-Origin: " + cors + "\r\nX-Content-Type-Options: nosniff\r\nX-Frame-Options: DENY\r\nReferrer-Policy: no-referrer
Content-Security-Policy: default-src 'self'" + (req_id.size()? std::string("\r\nX-Request-Id: ")+req_id : std::string()));
  send(c, r.c_str(), (int)r.size(), 0); closesock(c);
}; auto r=http_json(200, js); r.insert(r.find("\r\n\r\n"), "\r\nAccess-Control-Allow-Origin: *"); send(c, r.c_str(), (int)r.size(), 0); closesock(c); };
        auto reply_415 = [&](){ auto r=http_json(415, "{\"error\":\"unsupported media type\"}"); send(c, r.c_str(), (int)r.size(), 0); closesock(c); };
        // optional content-type check for POST
        if (method=="POST"){
          auto hEnd = req.find("\r\n\r\n");
          auto h = req.substr(0,hEnd);
          if (h.find("Content-Type: application/json")==std::string::npos &&
              h.find("content-type: application/json")==std::string::npos){
            reply_415(); return;
          }
        }
        if (method=="GET" && path=="/version"){
          std::ostringstream os; os << "{\"version\":\"" << HYPERGRID_VERSION_STRING << "\"}"; auto qmark = path.find("?"); bool prom = (qmark!=std::string::npos && path.find("format=prom", qmark)!=std::string::npos);
          if (prom){ std::ostringstream px; px<<"# HELP hypergrid_requests Total requests\n# TYPE hypergrid_requests counter\nhypergrid_requests "<<REQ.load()<<"\n"; px<<"# HELP hypergrid_inflight In-flight requests\n# TYPE hypergrid_inflight gauge\nhypergrid_inflight "<<INFLIGHT.load()<<"\n"; px<<"# HELP hypergrid_astar A* requests\n# TYPE hypergrid_astar counter\nhypergrid_astar "<<ASTAR.load()<<"\n"; px<<"# HELP hypergrid_cbs CBS requests\n# TYPE hypergrid_cbs counter\nhypergrid_cbs "<<CBS.load()<<"\n"; px<<"# HELP hypergrid_verify Verify requests\n# TYPE hypergrid_verify counter\nhypergrid_verify "<<VERIFY.load()<<"\n"; auto r = "HTTP/1.1 200 OK\r\nContent-Type: text/plain; version=0.0.4\r\nAccess-Control-Allow-Origin: *\r\nContent-Length: " + std::to_string(px.str().size()) + "\r\nConnection: close\r\n\r\n" + px.str(); send(c, r.c_str(), (int)r.size(), 0); closesock(c);} else { reply_json(os.str()); }
        } else if (method=="GET" && (path=="/healthz" || path=="/readyz")){
          reply_json("{\"status\":\"ok\"}");
        } else if (method=="GET" && path=="/limits"){
          int maxConc = 64; if (const char* env = std::getenv("HYPERGRID_MAX_CONC")) maxConc = std::atoi(env);
          reply_json(std::string("{\"max_concurrency\":") + std::to_string(maxConc) + ",\"rate_per_ip\":10,\"burst\":10,\"max_req_bytes\":1048576}");
        } else if (method=="GET" && path=="/config"){
          int maxConc = 64; if (const char* env = std::getenv("HYPERGRID_MAX_CONC")) maxConc = std::atoi(env);
          int rate = 10;   if (const char* env = std::getenv("HYPERGRID_RATE")) rate = std::atoi(env);
          int burst= 10;   if (const char* env = std::getenv("HYPERGRID_BURST")) burst = std::atoi(env);
          int maxreq= 1048576; if (const char* env = std::getenv("HYPERGRID_MAX_REQ")) maxreq = std::atoi(env);
          reply_json(std::string("{\"max_concurrency\":")+std::to_string(maxConc)+",\"rate_per_ip\":"+std::to_string(rate)+",\"burst\":"+std::to_string(burst)+",\"max_req_bytes\":"+std::to_string(maxreq)+"}");
        } else if (method=="GET" && path=="/metrics"){
          std::ostringstream os; os << "{\"requests\":"<<REQ.load()<<",\"inflight\":"<<INFLIGHT.load()<<",\"astar\":"<<ASTAR.load()<<",\"cbs\":"<<CBS.load()<<",\"verify\":"<<VERIFY.load()<<"}"; auto qmark = path.find("?"); bool prom = (qmark!=std::string::npos && path.find("format=prom", qmark)!=std::string::npos);
          if (prom){ std::ostringstream px; px<<"# HELP hypergrid_requests Total requests\n# TYPE hypergrid_requests counter\nhypergrid_requests "<<REQ.load()<<"\n"; px<<"# HELP hypergrid_inflight In-flight requests\n# TYPE hypergrid_inflight gauge\nhypergrid_inflight "<<INFLIGHT.load()<<"\n"; px<<"# HELP hypergrid_astar A* requests\n# TYPE hypergrid_astar counter\nhypergrid_astar "<<ASTAR.load()<<"\n"; px<<"# HELP hypergrid_cbs CBS requests\n# TYPE hypergrid_cbs counter\nhypergrid_cbs "<<CBS.load()<<"\n"; px<<"# HELP hypergrid_verify Verify requests\n# TYPE hypergrid_verify counter\nhypergrid_verify "<<VERIFY.load()<<"\n"; auto r = "HTTP/1.1 200 OK\r\nContent-Type: text/plain; version=0.0.4\r\nAccess-Control-Allow-Origin: *\r\nContent-Length: " + std::to_string(px.str().size()) + "\r\nConnection: close\r\n\r\n" + px.str(); send(c, r.c_str(), (int)r.size(), 0); closesock(c);} else { reply_json(os.str()); }
        }
      else if (method=="GET") {
        // Serve static files from HYPERGRID_WEB_ROOT (defaults to ./web) for any other GET path.
        std::string root = std::getenv("HYPERGRID_WEB_ROOT")? std::getenv("HYPERGRID_WEB_ROOT") : "web";
        std::string rel = path;
        if (rel == "/" || rel.empty()) rel = "/index.html";
        // basic sanitization
        if (rel.find("..") != std::string::npos) { auto r=http_json(400, "{\"error\":\"bad path\"}"); send(c, r.c_str(), (int)r.size(), 0); closesock(c); }
        else {
          std::string file = root + rel;
          FILE* f = fopen(file.c_str(), "rb");
          if (!f) { auto r=http_json(404, "{\"error\":\"not found\"}"); send(c, r.c_str(), (int)r.size(), 0); closesock(c); }
          else {
            fseek(f,0,SEEK_END); long sz = ftell(f); fseek(f,0,SEEK_SET);
            std::string buf; buf.resize(sz); fread(&buf[0],1,sz,f); fclose(f);
            const char* ct = "text/plain";
            if (rel.rfind(".html")!=std::string::npos) ct="text/html; charset=utf-8";
            else if (rel.rfind(".css")!=std::string::npos) ct="text/css; charset=utf-8";
            else if (rel.rfind(".js")!=std::string::npos) ct="application/javascript; charset=utf-8";
            std::string r = "HTTP/1.1 200 OK\r\nContent-Type: ";
            r += ct;
            r += "\r\nAccess-Control-Allow-Origin: *\r\nX-Content-Type-Options: nosniff\r\nX-Frame-Options: DENY\r\nReferrer-Policy: no-referrer
Content-Security-Policy: default-src 'self'\r\nContent-Length: " + std::to_string(buf.size()) + "\r\nConnection: close\r\n\r\n";
            r += buf;
            send(c, r.c_str(), (int)r.size(), 0); closesock(c);
          }
        }
      }
 else if (method=="GET" && path=="/openapi"){
          std::string spec = R"OPENAPI(
openapi: 3.1.0
info: { title: HyperGrid-AI REST, version: 9.0.0 }
paths:
  /version: { get: { responses: { "200": { description: OK } } } }
  /healthz: { get: { responses: { "200": { description: OK } } } }
  /readyz:  { get: { responses: { "200": { description: OK } } } }
  /limits:  { get: { responses: { "200": { description: JSON limits } } } }
  /metrics: { get: { responses: { "200": { description: JSON metrics } } } }
  /astar:   { post: { requestBody: { required: true }, responses: { "200": { description: JSON path } } } }
  /cbs:     { post: { requestBody: { required: true }, responses: { "200": { description: JSON MAPF } } } }
  /verify:  { post: { requestBody: { required: true }, responses: { "200": { description: JSON verification } } } }
)OPENAPI";
          auto r = "HTTP/1.1 200 OK\r\nContent-Type: text/yaml\r\nAccess-Control-Allow-Origin: *\r\nContent-Length: " + std::to_string(spec.size()) + "\r\nConnection: close\r\n\r\n" + spec;
          send(c, r.c_str(), (int)r.size(), 0); closesock(c);
        } else if (method=="POST" && path=="/astar"){
          const char* tok = std::getenv("HYPERGRID_AUTH_TOKEN");
          if (tok && tok[0]){
            auto auth = header_of(req, "Authorization");
            std::string need = std::string("Bearer ") + tok;
            if (auth != need){
              auto r=http_json(401, "{\"error\":\"unauthorized\"}"); send(c, r.c_str(), (int)r.size(), 0); closesock(c); return;
            }
          }
          ASTAR++;
          
          // expect {"map":"...", "start":[q,r], "goal":[q,r]}
          auto mpos = body.find("\"map\""); auto spos=body.find("\"start\""); auto gpos=body.find("\"goal\"");
          if (mpos==std::string::npos || spos==std::string::npos || gpos==std::string::npos){ reply_400(); return; }
          auto q1 = body.find('[', spos); auto c1=body.find(',', q1); auto e1=body.find(']', c1);
          int sq=std::stoi(body.substr(q1+1, c1-q1-1)); int sr=std::stoi(body.substr(c1+1, e1-c1-1));
          auto q2 = body.find('[', gpos); auto c2=body.find(',', q2); auto e2=body.find(']', c2);
          int gq=std::stoi(body.substr(q2+1, c2-q2-1)); int gr=std::stoi(body.substr(c2+1, e2-c2-1));
          auto mq = body.find('"', mpos); mq=body.find('"', mq+1); auto me=body.find('"', mq+1);
          std::string map = body.substr(mq+1, me-mq-1);
          Grid g = grid_from_any_text(map);
          auto pr = astar(g, Hex{sq,sr}, Hex{gq,gr});
          std::ostringstream os;
          if (!pr.found) os<<"{\"found\":false}";
          else {
            os<<"{\"found\":true,\"cost\":"<<pr.cost<<",\"path\":[";
            for (size_t i=0;i<pr.path.size();++i){ auto h=pr.path[i]; os<<"{\"q\":"<<h.q<<",\"r\":"<<h.r<<"}"; if(i+1<pr.path.size()) os<<","; }
            os<<"]}";
          }
          auto qmark = path.find("?"); bool prom = (qmark!=std::string::npos && path.find("format=prom", qmark)!=std::string::npos);
          if (prom){ std::ostringstream px; px<<"# HELP hypergrid_requests Total requests\n# TYPE hypergrid_requests counter\nhypergrid_requests "<<REQ.load()<<"\n"; px<<"# HELP hypergrid_inflight In-flight requests\n# TYPE hypergrid_inflight gauge\nhypergrid_inflight "<<INFLIGHT.load()<<"\n"; px<<"# HELP hypergrid_astar A* requests\n# TYPE hypergrid_astar counter\nhypergrid_astar "<<ASTAR.load()<<"\n"; px<<"# HELP hypergrid_cbs CBS requests\n# TYPE hypergrid_cbs counter\nhypergrid_cbs "<<CBS.load()<<"\n"; px<<"# HELP hypergrid_verify Verify requests\n# TYPE hypergrid_verify counter\nhypergrid_verify "<<VERIFY.load()<<"\n"; auto r = "HTTP/1.1 200 OK\r\nContent-Type: text/plain; version=0.0.4\r\nAccess-Control-Allow-Origin: *\r\nContent-Length: " + std::to_string(px.str().size()) + "\r\nConnection: close\r\n\r\n" + px.str(); send(c, r.c_str(), (int)r.size(), 0); closesock(c);} else { reply_json(os.str()); }
    
        } else if (method=="POST" && path=="/cbs"){
          const char* tok = std::getenv("HYPERGRID_AUTH_TOKEN");
          if (tok && tok[0]){
            auto auth = header_of(req, "Authorization");
            std::string need = std::string("Bearer ") + tok;
            if (auth != need){
              auto r=http_json(401, "{\"error\":\"unauthorized\"}"); send(c, r.c_str(), (int)r.size(), 0); closesock(c); return;
            }
          }
          CBS++;
          
          auto mpos = body.find("\"map\""); auto apos=body.find("\"agents\"");
          if (mpos==std::string::npos || apos==std::string::npos){ reply_400(); return; }
          auto mq = body.find('"', mpos); mq=body.find('"', mq+1); auto me=body.find('"', mq+1);
          std::string map = body.substr(mq+1, me-mq-1);
          auto aq = body.find('{', apos); int depth=0; size_t k=aq; for (;k<body.size();++k){ if(body[k]=='{') depth++; else if(body[k]=='}'){ depth--; if(depth==0){ k++; break; } } }
          std::string agents_json = body.substr(aq, k-aq);
          bool allow_wait = body.find("\"allow_wait\":true")!=std::string::npos;
          bool hold_goals = body.find("\"hold_goals\":true")!=std::string::npos;
          int max_nodes = 10000; auto mn=body.find("\"max_nodes\""); if (mn!=std::string::npos){ auto c=body.find(":",mn); auto e=body.find_first_of(",}\n",c+1); max_nodes = std::atoi(body.substr(c+1, e-c-1).c_str()); }
          std::string objective = body.find("\"objective\":\"makespan\"")!=std::string::npos? "makespan":"soc";
          double ecbs_w = 1.0; auto ew=body.find("\"ecbs_w\""); if (ew!=std::string::npos){ auto c=body.find(":",ew); auto e=body.find_first_of(",}\n",c+1); ecbs_w = std::stod(body.substr(c+1, e-c-1)); }
          std::string heuristic = "card";
          if (body.find("\"heuristic\":\"first\"")!=std::string::npos) heuristic="first";
          else if (body.find("\"heuristic\":\"maxdelta\"")!=std::string::npos) heuristic="maxdelta";
          Grid g = grid_from_any_text(map);
          std::vector<Agent> A;
          size_t pos=0; while(true){
            auto s1 = agents_json.find("\"start\"", pos); if (s1==std::string::npos) break;
            auto q1 = agents_json.find("\"q\"", s1); if (q1==std::string::npos) break;
            auto c1 = agents_json.find(":", q1); auto comma1 = agents_json.find(",", c1+1);
            int sq = std::stoi(agents_json.substr(c1+1, comma1-c1-1));
            auto r1 = agents_json.find("\"r\"", comma1); auto c2 = agents_json.find(":", r1); auto close1 = agents_json.find("}", c2);
            int sr = std::stoi(agents_json.substr(c2+1, close1-c2-1));
            auto g1 = agents_json.find("\"goal\"", close1); if (g1==std::string::npos) break;
            auto q2 = agents_json.find("\"q\"", g1); auto cq2 = agents_json.find(":", q2); auto comma2 = agents_json.find(",", cq2+1);
            int gq = std::stoi(agents_json.substr(cq2+1, comma2-cq2-1));
            auto r2 = agents_json.find("\"r\"", comma2); auto cr2 = agents_json.find(":", r2); auto close2 = agents_json.find("}", cr2);
            int gr = std::stoi(agents_json.substr(cr2+1, close2-cr2-1));
            A.push_back(Agent{Hex{sq,sr}, Hex{gq,gr}});
            pos = close2;
          }
          CBSObjective obj = (objective=="makespan"? CBSObjective::Makespan : CBSObjective::SumOfCosts);
          CBSHeuristic heu = (heuristic=="first"? CBSHeuristic::FirstConflict : (heuristic=="maxdelta"? CBSHeuristic::MaxDelta : CBSHeuristic::CardinalityFirst));
          auto R = cbs_solve(g, A, /*t0*/0, /*allow_wait*/allow_wait, obj, heu, /*use_lb*/true, max_nodes, ecbs_w);
          if (hold_goals && R.found) extend_to_makespan(R.paths, 0);
          std::ostringstream os;
          if (!R.found){ os << "{\"found\":false,\"nodes\":"<<R.nodes_expanded<<"}"; }
          else {
            os << "{\"found\":true,\"nodes\":"<<R.nodes_expanded<<",\"cost\":"<<R.cost<<",\"paths\":[";
            for (size_t i=0;i<R.paths.size();++i){
              auto &tp = R.paths[i];
              os << "{\"cost\":"<<tp.cost<<",\"steps\":[";
              for (size_t k=0;k<tp.steps.size();++k){ auto st=tp.steps[k]; os << "{\"q\":"<<st.h.q<<",\"r\":"<<st.h.r<<",\"t\":"<<st.t<<"}"; if(k+1<tp.steps.size()) os << ","; }
              os << "]}"; if (i+1<R.paths.size()) os << ",";
            }
            os << "]}";
          }
          auto qmark = path.find("?"); bool prom = (qmark!=std::string::npos && path.find("format=prom", qmark)!=std::string::npos);
          if (prom){ std::ostringstream px; px<<"# HELP hypergrid_requests Total requests\n# TYPE hypergrid_requests counter\nhypergrid_requests "<<REQ.load()<<"\n"; px<<"# HELP hypergrid_inflight In-flight requests\n# TYPE hypergrid_inflight gauge\nhypergrid_inflight "<<INFLIGHT.load()<<"\n"; px<<"# HELP hypergrid_astar A* requests\n# TYPE hypergrid_astar counter\nhypergrid_astar "<<ASTAR.load()<<"\n"; px<<"# HELP hypergrid_cbs CBS requests\n# TYPE hypergrid_cbs counter\nhypergrid_cbs "<<CBS.load()<<"\n"; px<<"# HELP hypergrid_verify Verify requests\n# TYPE hypergrid_verify counter\nhypergrid_verify "<<VERIFY.load()<<"\n"; auto r = "HTTP/1.1 200 OK\r\nContent-Type: text/plain; version=0.0.4\r\nAccess-Control-Allow-Origin: *\r\nContent-Length: " + std::to_string(px.str().size()) + "\r\nConnection: close\r\n\r\n" + px.str(); send(c, r.c_str(), (int)r.size(), 0); closesock(c);} else { reply_json(os.str()); }
    
        } else if (method=="POST" && path=="/verify"){
          const char* tok = std::getenv("HYPERGRID_AUTH_TOKEN");
          if (tok && tok[0]){
            auto auth = header_of(req, "Authorization");
            std::string need = std::string("Bearer ") + tok;
            if (auth != need){
              auto r=http_json(401, "{\"error\":\"unauthorized\"}"); send(c, r.c_str(), (int)r.size(), 0); closesock(c); return;
            }
          }
          VERIFY++;
          
          auto mpos = body.find("\"map\""); auto spos=body.find("\"solution\"");
          if (mpos==std::string::npos || spos==std::string::npos){ reply_400(); return; }
          auto mq = body.find('"', mpos); mq=body.find('"', mq+1); auto me=body.find('"', mq+1);
          std::string map = body.substr(mq+1, me-mq-1);
          Grid g = grid_from_any_text(map);
          auto q = body.find('{', spos); int depth=0; size_t k=q; for (;k<body.size();++k){ if(body[k]=='{') depth++; else if(body[k]=='}'){ depth--; if(depth==0){ k++; break; } } }
          std::string sol = body.substr(q, k-q);
          auto V = verify_multi_json(g, sol);
          std::ostringstream os; os << "{\"ok\":"<<(V.ok?"true":"false")<<",\"errors\":"<<V.errors.size()<<"}";
          auto qmark = path.find("?"); bool prom = (qmark!=std::string::npos && path.find("format=prom", qmark)!=std::string::npos);
          if (prom){ std::ostringstream px; px<<"# HELP hypergrid_requests Total requests\n# TYPE hypergrid_requests counter\nhypergrid_requests "<<REQ.load()<<"\n"; px<<"# HELP hypergrid_inflight In-flight requests\n# TYPE hypergrid_inflight gauge\nhypergrid_inflight "<<INFLIGHT.load()<<"\n"; px<<"# HELP hypergrid_astar A* requests\n# TYPE hypergrid_astar counter\nhypergrid_astar "<<ASTAR.load()<<"\n"; px<<"# HELP hypergrid_cbs CBS requests\n# TYPE hypergrid_cbs counter\nhypergrid_cbs "<<CBS.load()<<"\n"; px<<"# HELP hypergrid_verify Verify requests\n# TYPE hypergrid_verify counter\nhypergrid_verify "<<VERIFY.load()<<"\n"; auto r = "HTTP/1.1 200 OK\r\nContent-Type: text/plain; version=0.0.4\r\nAccess-Control-Allow-Origin: *\r\nContent-Length: " + std::to_string(px.str().size()) + "\r\nConnection: close\r\n\r\n" + px.str(); send(c, r.c_str(), (int)r.size(), 0); closesock(c);} else { reply_json(os.str()); }
    
        } else {
          auto r=http_json(404, "{\"error\":\"not found\"}"); send(c, r.c_str(), (int)r.size(), 0); closesock(c);
        }
      } catch(...){
        auto r=http_json(500, "{\"error\":\"internal\"}"); r.insert(r.find("\r\n\r\n"), "\r\nAccess-Control-Allow-Origin: *\r\nX-Content-Type-Options: nosniff\r\nX-Frame-Options: DENY\r\nReferrer-Policy: no-referrer
Content-Security-Policy: default-src 'self'\r\nX-Request-Id: "+req_id); send(c, r.c_str(), (int)r.size(), 0); closesock(c);
      }
      auto __t1 = std::chrono::steady_clock::now();
      auto __ms = std::chrono::duration_cast<std::chrono::milliseconds>(__t1-__t0).count();
      fprintf(stderr, "{\"ts\":%lld,\"req_id\":%lld,\"method\":\"%s\",\"path\":\"%s\",\"inflight\":%d,\"latency_ms\":%lld}\n", (long long)time(nullptr), (long long)rid, method.c_str(), path.c_str(), (int)INFLIGHT.load(), (long long)__ms);
    }).detach();
}return 0;
}
