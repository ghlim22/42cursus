#include "Utils.hpp"
#include <arpa/inet.h>
#include <cassert>
#include <cstdlib>
#include <cstring>
#include <iostream>
#include <netinet/in.h>
#include <sys/_types/_in_port_t.h>
#include <sys/_types/_socklen_t.h>
#include <sys/socket.h>
#include <unistd.h>

void Utils::ConfigAddr(struct sockaddr_in *outAddr, const in_port_t port)
{
  // IPv4 only
  assert(outAddr != NULL);
  std::memset(outAddr, 0, sizeof(struct sockaddr_in));
  outAddr->sin_family      = AF_INET;
  outAddr->sin_port        = htons(port);
  outAddr->sin_addr.s_addr = htonl(INADDR_ANY);
}

void Utils::PrintAddress(struct sockaddr *sa)
{
  char      buf[INET6_ADDRSTRLEN];
  void     *numericAddress;
  in_port_t port;

  switch (sa->sa_family) {
  case AF_INET:
    numericAddress = &((struct sockaddr_in *)sa)->sin_addr;
    port           = ((struct sockaddr_in *)sa)->sin_port;
    break;
  case AF_INET6:
    numericAddress = &((struct sockaddr_in6 *)sa)->sin6_addr;
    port           = ((struct sockaddr_in6 *)sa)->sin6_port;
    break;
  default:
    // unknown address family
    return;
  }

  if (inet_ntop(sa->sa_family, numericAddress, buf, INET6_ADDRSTRLEN) != NULL) {
    std::cout << buf << ":" << port;
    return;
  }
  // failed to convert numeric to printable.
}

void Utils::PrintAddress(const int sock)
{
  struct sockaddr_storage ss;
  socklen_t               len = sizeof(struct sockaddr_storage);

  if (getsockname(sock, (struct sockaddr *)&ss, &len) < 0) {
    ; // failed
  }
  PrintAddress((struct sockaddr *)&ss);
}

Client *Utils::PutNicknameGetClient(const std::string &nickname)
{
    for(std::map<int, Client>::iterator it = irc::clientList.begin(); it != irc::clientList.end(); ++it) 
    {
        if (it->second.GetNickname() == nickname)
        {
            return &(it->second);
        }
    }
    return NULL;
}
