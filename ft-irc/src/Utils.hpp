#pragma once

#include "Client.hpp"
#include "irc.hpp"
#include <netdb.h>
#include <netinet/in.h>
#include <string>
#include <sys/socket.h>

#define RED    "\e[1;31m"
#define WHITE  "\e[0;37m"
#define GREY   "\e[1;32m"
#define YELLOW "\e[1;33m"

namespace identifier
{

}
class Utils
{
public:
  static void    ConfigAddr(struct sockaddr_in *outAddr, const in_port_t port);
  static Client *PutNicknameGetClient(const std::string &nickname);
  static void    PrintAddress(struct sockaddr *sa);
  static void    PrintAddress(const int sock);
};
