#include "Client.hpp"
#include "Server.hpp"
#include "irc.hpp"
#include <cstdlib>
#include <exception>
#include <iostream>
#include <string>
#include <sys/_types/_in_port_t.h>

namespace irc
{
std::string                    serverPasswd;
std::map<int, Client>          clientList;
std::map<std::string, Channel> channelList;
std::time_t                    createdTime;
} // namespace irc

int main(int argc, char *argv[])
{
  if (argc != 3) {
    std::cout << "Parameter(s): <Port> <Password>" << std::endl;
    return 0;
  }

  in_port_t port    = std::atoi(argv[1]);
  irc::serverPasswd = argv[2];
  irc::createdTime  = std::time(NULL);

  try {
    Server serv(port);
    serv.Start();
    serv.Close();
  } catch (std::exception &e) {
    std::cerr << e.what() << std::endl;
    // clean up!
  }

  return 0;
}
