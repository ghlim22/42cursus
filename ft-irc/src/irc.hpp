#pragma once

#include "Client.hpp"
#include "Channel.hpp"
#include <ctime>
#include <map>
#include <string>

namespace irc
{

extern std::string serverPasswd;

extern std::map<int, Client> clientList;
extern std::map<std::string, Channel> channelList;

extern std::time_t createdTime;
} // namespace irc

#define NETWORK_NAME ("ft_irc")
#define SERVER_NAME ("irc.local")
#define VERSION ("ft_irc1.0")

#define AVAILABLE_USER_MODES ("o")
#define AVAILABLE_CHANNEL_MODES ("itkol")

#define NICKLEN (10)
#define USERLEN (20)
