#pragma once

#include "Channel.hpp"
#include <map>
#include <netdb.h>
#include <string>
#include <sys/socket.h>
#include <vector>

#define ADD    (1)
#define DELETE (0)

class Channel;

class Client
{
public:
  Client();
  Client(const int sock);
  ~Client();
  Client(const Client &other);
  Client &operator=(const Client &other);

  const std::string                      &GetNickname() const;
  const std::string                      &GetUsername() const;
  const std::string                      &GetQuitMessage() const;
  const std::map<std::string, Channel *> &GetChannelList() const;
  const std::map<int, Client *>          &GetClientList() const;

  void SetNickname(const std::string &nickname);
  void SetUsername(const std::string &username);
  void SetRealname(const std::string &realname);
  void SetQuitmessage(const std::string &message);
  void SetChannelList(Channel *channel, bool b);
  void SetClientList(Client *client, bool b);

  void PutIntoRecvBuffer(const std::string &data);
  void PutIntoSendBuffer(const std::string &data);

  bool        GotMessage() const;
  std::string PopMessage();

  const std::string &GetSendBuffer() const;
  void               FlushSendBuffer();
  bool               IsSendBufferEmpty() const;

  bool IsPassed() const;
  void SetPassed(const bool passed);

  bool IsRegistered() const;
  void SetRegistered(const bool registered);

  bool IsConnected() const;
  void SetConnected(const bool flag);

  int GetFd() const;

  void EraseClient(const int fd);

  void LeaveServer();

private:
  bool mbRegistered;
  bool mbConnected;
  bool mbPassed;
  int  mSock;

  std::string mNickname;
  std::string mUsername;
  std::string mRealname;
  std::string mQuitMessage;

  std::string mRecvBuffer;
  std::string mSendBuffer;

  std::map<std::string, Channel *> mChannelList;
  std::map<int, Client *>          mClientList;
};
