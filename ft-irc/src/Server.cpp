#include "Server.hpp"
#include "Client.hpp"
#include "MsgHandler.hpp"
#include "Utils.hpp"
#include "irc.hpp"
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <iostream>
#include <map>
#include <netinet/in.h>
#include <ostream>
#include <stdexcept>
#include <sys/_types/_ssize_t.h>
#include <sys/event.h>
#include <sys/fcntl.h>
#include <sys/socket.h>
#include <unistd.h>

bool Server::bInterrupted = false;

Server::Server(const in_port_t port)
  : mKqueue(-1)
  , mListener(-1)
  , mPort(port)
{
  signal(SIGINT, Server::Suspend);
  signal(SIGQUIT, Server::Suspend);
  mKqueue = kqueue();
  if (mKqueue < 0) {
    throw std::runtime_error("kqueue() creation error");
  }
  configListener();
}

Server::~Server() {}

void Server::Start()
{
  struct kevent eventList[EVENT_LIST_SIZE];
  while (!bInterrupted) {
    const int eventCount = kevent(mKqueue, &mChangeList[0], mChangeList.size(), eventList, EVENT_LIST_SIZE, NULL);
    if (!bInterrupted && eventCount < 0) {
      throw std::runtime_error("kevent() error");
    }
    mChangeList.clear();

    for (int i = 0; !bInterrupted && i < eventCount; ++i) {

      const int fd = eventList[i].ident;

      if (eventList[i].flags & EV_ERROR) {
        throw std::runtime_error(strerror(eventList[i].data));
      }

      if (eventList[i].flags & EV_EOF) {
        disconnect(irc::clientList[fd]);
        continue;
      }

      if (fd == mListener) {
        acceptConnection();
        continue;
      }

      handleClient(fd, eventList[i].filter);
    }
  }
}

void Server::Close()
{
  std::map<int, Client>::iterator i;

  for (i = irc::clientList.begin(); i != irc::clientList.end(); ++i) {
    close(i->second.GetFd());
  }

  if (mListener != -1) {
    close(mListener);
  }
  if (mKqueue != -1) {
    close(mKqueue);
  }
}

void Server::Suspend(int signo)
{
  std::cout << "Signal: " << signo << std::endl;
  Server::bInterrupted = true;
}

/* Private member functions */

Server::Server() {}

Server::Server(const Server &other) { (void)other; }

Server &Server::operator=(const Server &other)
{
  (void)other;
  return *this;
}

void Server::acceptConnection()
{
  struct sockaddr_in remoteAddress;
  socklen_t          len = sizeof(struct sockaddr_in);

  int fd = accept(mListener, (struct sockaddr *)&remoteAddress, &len);
  if (fd < 0) {
    throw std::runtime_error("accept() error");
  }
  if (fcntl(fd, F_SETFL, O_NONBLOCK) < 0) {
    throw std::runtime_error("fcntl() error");
  }

  std::cout << "New connection - ";
  Utils::PrintAddress((struct sockaddr *)&remoteAddress);
  std::cout << std::endl;

  registerChangelist(fd, EVFILT_READ, EV_ADD, 0, 0, NULL);
  registerChangelist(fd, EVFILT_WRITE, EV_ADD, 0, 0, NULL);
  irc::clientList[fd] = Client(fd);
  irc::clientList[fd].SetConnected(true);
}

void Server::configListener()
{
  if ((mListener = socket(PF_INET, SOCK_STREAM, IPPROTO_TCP)) < 0) {
    throw std::runtime_error("failed to create socket");
  }

  int yes = 1;
  if (setsockopt(mListener, SOL_SOCKET, SO_REUSEADDR, &yes, sizeof(int)) < 0) {
    throw std::runtime_error("failed to set socket option");
  }

  struct sockaddr_in addr;
  Utils::ConfigAddr(&addr, mPort);
  if (bind(mListener, (struct sockaddr *)&addr, sizeof(sockaddr_in)) < 0) {
    close(mListener);
  }

  if (listen(mListener, SOMAXCONN) < 0) {
    throw std::runtime_error("failed to set listener socket");
  }

  if (fcntl(mListener, F_SETFL, O_NONBLOCK) < 0) {
    throw std::runtime_error("failed to set the listener socket as a non-blocking socket");
  }

  registerChangelist(mListener, EVFILT_READ, EV_ADD, 0, 0, NULL);

  std::cout << "Server socket binded to ";
  Utils::PrintAddress(mListener);
  std::cout << std::endl;
}

void Server::disconnect(Client &clnt)
{
  clnt.LeaveServer();
  close(clnt.GetFd());
  irc::clientList.erase(clnt.GetFd());
  std::cout << "Disconnected: " << clnt.GetFd() << std::endl;
}

void Server::handleClient(const int fd, const int filter)
{
  std::map<int, Client>::iterator i = irc::clientList.find(fd);
  if (i == irc::clientList.end()) {
    return;
  }
  Client &clnt = i->second;
  if (!clnt.IsConnected() && clnt.IsSendBufferEmpty()) {
    disconnect(clnt);
    return;
  }

  switch (filter) {
  case EVFILT_WRITE:
    sendTo(clnt);
    break;
  case EVFILT_READ:
    receiveFrom(clnt);
    MsgHandler::HandleRequest(clnt);
    break;
  default:
    assert(false);
    break;
  }
}

void Server::receiveFrom(Client &clnt)
{
  if (!clnt.IsConnected()) {
    return;
  }

  char          buf[RECV_BUF_SIZE];
  const ssize_t nbytes = recv(clnt.GetFd(), buf, sizeof(buf) - 1, 0);

  if (nbytes <= 0) {
    if (nbytes < 0) {
      std::cerr << clnt.GetFd() << ": recv() error" << std::endl;
    }
    disconnect(clnt);
    return;
  }

  buf[nbytes] = '\0';
  clnt.PutIntoRecvBuffer(buf);

  std::cout << "----- recv() from " << clnt.GetFd() << "-----" << std::endl;
  std::cout << buf << std::endl;
}

void Server::registerChangelist(const uintptr_t ident, const short filter, const u_short flags, const u_int fflags,
                                const int64_t data, void *udata)
{
  struct kevent kv;

  EV_SET(&kv, ident, filter, flags, fflags, data, udata);
  mChangeList.push_back(kv);
}

void Server::sendTo(Client &clnt)
{
  if (clnt.IsSendBufferEmpty()) {
    return;
  }

  const std::string &buf    = clnt.GetSendBuffer();
  const ssize_t      nbytes = send(clnt.GetFd(), buf.c_str(), buf.size(), 0);
  if (nbytes < 0 || (size_t)nbytes != buf.size()) {
    std::cerr << clnt.GetFd() << ": send() error" << std::endl;
    disconnect(clnt);
    return;
  }

  std::cout << "----- send() to " << clnt.GetFd() << "-----" << std::endl;
  std::cout << buf << std::endl;

  clnt.FlushSendBuffer();
}
