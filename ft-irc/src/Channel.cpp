#include "Channel.hpp"
#include "Utils.hpp"

Channel::Channel()
{
    
}

Channel::Channel(const std::string &name) 
  : mbModeI(false)
  , mbModeT(true)
  , mbModeK(false)
  , mbModeL(false)
  , mLimit(0)
  , mCreatedTime (std::time(NULL))
  , mKey("")
  , mName(name)
  , mTopic("")
{
}

Channel::~Channel()
{

}

size_t Channel::GetLimit() const
{
    return (mLimit);
}

bool Channel::GetModeI() const
{
    return (mbModeI);
}

bool Channel::GetModeT() const
{
    return (mbModeT);
}

bool Channel::GetModeK() const
{
    return (mbModeK);
}

bool Channel::GetModeL() const
{
    return (mbModeL);
}

std::time_t Channel::GetCreatedTime() const
{
    return (mCreatedTime);
}

const std::string& Channel::GetKey() const
{
    return (mKey);
}

const std::string& Channel::GetName() const
{
    return (mName);
}

const std::string& Channel::GetTopic() const
{
    return (mTopic);
}


const std::map<int, Client *>& Channel::GetAdminList() const
{
    return (mAdminList);
}

const std::map<int, Client *>& Channel::GetInviteList() const
{
    return (mInviteList);
}

const std::map<int, Client *>& Channel::GetClientList() const
{
    return (mClientList);
}

void Channel::SetLimit(size_t i)
{
    mLimit = i;
}

void Channel::SetModeI(bool b)
{
    mbModeI = b;
}

void Channel::SetModeT(bool b)
{
    mbModeT = b;
}

void Channel::SetModeK(bool b)
{
    mbModeK = b;
}

void Channel::SetModeL(bool b)
{
    mbModeL = b;
}

void Channel::SetKey(const std::string& name)
{
    mKey = name;
}

void Channel::SetName(const std::string& name)
{
    mName = name;
}

void Channel::SetTopic(const std::string& name)
{
    mTopic = name;
}

void Channel::SetAdminList(Client* clnt, bool b)
{
    const int& fd = clnt->GetFd();
    if (b == ADD)
    {
        mAdminList.insert(std::make_pair(fd, clnt));
    }
    else if (b == DELETE)
    {
        std::map<int, Client *>::iterator itKickList = mAdminList.find(fd);
        if (itKickList != mAdminList.end()) {
            mAdminList.erase(fd);
        }
    }
}

void Channel::SetInviteList(Client* clnt, bool b)
{
    const int& fd = clnt->GetFd();
    if (b == ADD)
    {
        mInviteList.insert(std::make_pair(fd, clnt));
    }
    else if (b == DELETE)
    {
        std::map<int, Client *>::iterator itKickList = mInviteList.find(fd);
        if (itKickList != mInviteList.end()) {
            mInviteList.erase(fd);
        }
    }
}


void Channel::SetClientList(Client* clnt, bool b)
{
    const int& fd = clnt->GetFd();
    if (b == ADD)
    {
        mClientList.insert(std::make_pair(fd, clnt));
    }
    else if (b == DELETE)
    {
        std::map<int, Client *>::iterator itKickList = mClientList.find(fd);
        if (itKickList != mClientList.end()) {
            mClientList.erase(fd);
        }
    }
}

void Channel::EraseClient(const int fd)
{
	std::map<int, Client *>::const_iterator it = mClientList.find(fd);
	if (it != mClientList.end())
	{
		mClientList.erase(fd);
	}
	it = mAdminList.find(fd);
	if (it != mAdminList.end())
	{
		mAdminList.erase(fd);
	}
	it = mInviteList.find(fd);
	if (it != mInviteList.end())
	{
		mInviteList.erase(fd);
	}

	std::stringstream ss;
	ss << ":" << irc::clientList[fd].GetNickname() << " QUIT :Quit: " << irc::clientList[fd].GetQuitMessage() << "\r\n";
	Broadcast(ss.str());
}

void Channel::Broadcast(const std::string &msg)
{
	std::map<int, Client *>::const_iterator it; 
	for (it = mClientList.begin(); it != mClientList.end(); ++it) {
		it->second->PutIntoSendBuffer(msg);
	}
}
