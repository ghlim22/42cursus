#pragma once

#include "Client.hpp"
#include <cstdint>
#include <list>
#include <map>
#include <sys/_types/_in_port_t.h>
#include <sys/_types/_u_short.h>
#include <sys/event.h>
#include <vector>

class Server
{
  enum eSize { EVENT_LIST_SIZE = 32, RECV_BUF_SIZE = 256 };

public:
  Server(const in_port_t port);
  ~Server();

  void Start();
  void Close();

  static void Suspend(int signo);

private:
  Server();
  Server(const Server &other);

  Server &operator=(const Server &other);

  void acceptConnection();
  void configListener();
  void disconnect(Client &clnt);
  void handleClient(const int fd, const int filter);
  void receiveFrom(Client &clnt);
  void registerChangelist(const uintptr_t ident, const short filter, const u_short flags, const u_int fflags,
                          const int64_t data, void *udata);
  void sendTo(Client &clnt); 

private:
  int       mKqueue;
  int       mListener;
  in_port_t mPort;

  std::vector<struct kevent> mChangeList;

  static bool bInterrupted;
};
