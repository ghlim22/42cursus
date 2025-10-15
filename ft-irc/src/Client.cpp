#include "Client.hpp"
#include "irc.hpp"
#include <cassert>
#include <ios>
#include <iostream>
#include <string>
#include <unistd.h>

Client::Client()
  : mbRegistered(false)
  , mbConnected(false)
  , mbPassed(false)
  , mSock(-1)
  , mNickname("")
  , mUsername("")
  , mRealname("")
  , mQuitMessage("")
{
}

Client::Client(const int sock)
  : mbRegistered(false)
  , mbConnected(false)
  , mbPassed(false)
  , mSock(sock)
  , mNickname("")
  , mUsername("")
  , mRealname("")
  , mQuitMessage("")
{
}

Client::Client(const Client &other) { *this = other; }

Client &Client::operator=(const Client &other)
{
  if (this == &other) {
    return *this;
  }

  mbRegistered = other.mbRegistered;
  mbConnected  = other.mbConnected;
  mbPassed     = other.mbPassed;
  mSock        = other.mSock;
  mNickname    = other.mNickname;
  mUsername    = other.mUsername;
  mRealname    = other.mRealname;
  mQuitMessage = other.mQuitMessage;
  mRecvBuffer  = other.mRecvBuffer;
  mSendBuffer  = other.mSendBuffer;

  return *this;
}

Client::~Client()
{
  // Client의 소멸자에서 client의 fd를 close하거나, client가 속해있던 채널에서 나가는 등의
  // clean up을 수행하지 않는다.
  // 다른 명시적인 clean up 메서드를 만들어 사용한다.
}

const std::string &Client::GetNickname() const { return (mNickname); }

const std::string &Client::GetUsername() const { return (mUsername); }

const std::string &Client::GetQuitMessage() const { return (mQuitMessage); }

const std::map<std::string, Channel *> &Client::GetChannelList() const { return (mChannelList); }

const std::map<int, Client *> &Client::GetClientList() const { return (mClientList); }

void Client::SetNickname(const std::string &nickname) { mNickname = nickname; }

void Client::SetUsername(const std::string &username) { mUsername = username; }

void Client::SetRealname(const std::string &realname) { mRealname = realname; }

void Client::SetQuitmessage(const std::string &message) { mQuitMessage = message; }

void Client::SetChannelList(Channel *channel, bool b)
{
  const std::string &name = channel->GetName();
  if (b == ADD) {
    mChannelList.insert(std::make_pair(name, channel));
  } else if (b == DELETE) {
    std::map<std::string, Channel *>::iterator itChannelList = mChannelList.find(name);
    if (itChannelList != mChannelList.end()) {
      mChannelList.erase(name);
    }
  }
}

void Client::SetClientList(Client *client, bool b)
{
  const int &fd = client->GetFd();
  if (b == ADD) {
    mClientList.insert(std::make_pair(fd, client));
  } else if (b == DELETE) {
    std::map<int, Client *>::iterator itClientList = mClientList.find(fd);
    if (itClientList != mClientList.end()) {
      mClientList.erase(fd);
    }
  }
}

void Client::PutIntoRecvBuffer(const std::string &data) { mRecvBuffer += data; }

void Client::PutIntoSendBuffer(const std::string &data) { mSendBuffer += data; }

bool Client::GotMessage() const
{
  if (mRecvBuffer.find('\r') != std::string::npos) {
    return true;
  }
  if (mRecvBuffer.find('\n') != std::string::npos) {
    return true;
  }
  return false;
}

std::string Client::PopMessage()
{
  std::string            msg;
  std::string::size_type pos;

  if ((pos = mRecvBuffer.find('\r')) != std::string::npos) {
    msg = mRecvBuffer.substr(0, pos);
    mRecvBuffer.erase(0, pos + 1);
    if (!mRecvBuffer.empty() && mRecvBuffer[0] == '\n') {
      mRecvBuffer.erase(0, 1);
    }
  } else if ((pos = mRecvBuffer.find('\n')) != std::string::npos) {
    msg = mRecvBuffer.substr(0, pos);
    mRecvBuffer.erase(0, pos + 1);
  }
  return msg;
}

const std::string &Client::GetSendBuffer() const { return mSendBuffer; }

void Client::FlushSendBuffer() { mSendBuffer.clear(); }

bool Client::IsSendBufferEmpty() const { return mSendBuffer.empty(); }

bool Client::IsPassed() const { return mbPassed; }

void Client::SetPassed(const bool passed) { mbPassed = passed; }

bool Client::IsRegistered() const { return mbRegistered; }

void Client::SetRegistered(const bool registered) { mbRegistered = registered; }

bool Client::IsConnected() const { return mbConnected; }

void Client::SetConnected(const bool flag) { mbConnected = flag; }

int Client::GetFd() const { return mSock; }

void Client::EraseClient(const int fd)
{
	std::map<int, Client *>::const_iterator it = mClientList.find(fd);
	if (it != mClientList.end())
	{
		mClientList.erase(fd);
	}

	std::stringstream ss;
	ss << ":" << irc::clientList[fd].GetNickname() << " QUIT :Quit: " << irc::clientList[fd].GetQuitMessage() << "\r\n";
	it->second->PutIntoSendBuffer(ss.str());
}

void Client::LeaveServer()
{
  for (std::map<std::string, Channel *>::iterator it = mChannelList.begin(); it != mChannelList.end(); ++it) {
    it->second->EraseClient(this->GetFd());
    if (it->second->GetClientList().size() == 0) {
      irc::channelList.erase(it->second->GetName());
    }
  }
  for (std::map<int, Client *>::iterator it = mClientList.begin(); it != mClientList.end(); ++it) {
    it->second->EraseClient(this->GetFd());
  }
}
