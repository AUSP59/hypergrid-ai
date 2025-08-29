// SPDX-License-Identifier: Apache-2.0
\
// Minimal C++ client (POSIX). Build with: g++ -std=c++17 rest_client_cpp.cpp -o rest_client
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <string>
#include <iostream>
int main(){
  int s = socket(AF_INET, SOCK_STREAM, 0);
  sockaddr_in a{}; a.sin_family=AF_INET; a.sin_port=htons(8080); inet_pton(AF_INET,"127.0.0.1",&a.sin_addr);
  connect(s,(sockaddr*)&a,sizeof(a));
  std::string body = "{\"map\":\"W=7 H=7\\n.......\\n\",\"start\":[0,0],\"goal\":[3,-3]}";
  std::string req = "POST /astar HTTP/1.1\r\nHost: localhost\r\nContent-Type: application/json\r\nContent-Length: "+std::to_string(body.size())+"\r\n\r\n"+body;
  send(s, req.c_str(), req.size(), 0);
  char buf[4096]; int n=recv(s, buf, sizeof(buf), 0);
  std::cout.write(buf, n);
  close(s);
}
