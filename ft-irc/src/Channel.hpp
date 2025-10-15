#pragma once

#include "Client.hpp"
#include <ctime>
#include <map>
#include <sstream>
#include <string>
#include <vector>

#define ADD    (1)
#define DELETE (0)

class Client;

class Channel
{
public:
  Channel();
  Channel(const std::string &name);
  ~Channel();

  bool GetModeI() const;
  bool GetModeT() const;
  bool GetModeK() const;
  bool GetModeL() const;

  size_t GetLimit() const;

  const std::string &GetKey() const;
  const std::string &GetName() const;
  const std::string &GetTopic() const;
  std::time_t        GetCreatedTime() const;

  const std::map<int, Client *> &GetAdminList() const;
  const std::map<int, Client *> &GetInviteList() const;
  const std::map<int, Client *> &GetClientList() const;

  void SetModeI(bool b);
  void SetModeT(bool b);
  void SetModeK(bool b);
  void SetModeL(bool b);

  void SetLimit(size_t i);

  void SetKey(const std::string &name);
  void SetName(const std::string &name);
  void SetTopic(const std::string &name);

  void SetAdminList(Client *clnt, bool b);
  void SetInviteList(Client *clnt, bool b);
  void SetClientList(Client *clnt, bool b);

  void EraseClient(const int fd);

  void Broadcast(const std::string &msg);

private:
  bool   mbModeI;
  bool   mbModeT;
  bool   mbModeK;
  bool   mbModeL;
  size_t mLimit;

  std::time_t mCreatedTime;
  std::string mKey;
  std::string mName;
  std::string mTopic;

  std::map<int, Client *> mAdminList;
  std::map<int, Client *> mInviteList;
  std::map<int, Client *> mClientList;
};
