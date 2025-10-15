#pragma once

#include "Client.hpp"
#include <cstdarg>
#include <vector>

// ERR
#define STR_ERR_UNKNOWNERROR(command, problrem, info)     command + "[" + problrem + "] :" + info;
#define STR_ERR_NOSUCHNICK(nickname)     nickname + " :No such nick/channel";
#define STR_ERR_NOSUCHSERVER(servername) std::string(servername) + " :No such server";
#define STR_ERR_NOSUCHCHANNEL(channel)   channel + ":No such channel";
#define STR_ERR_TOOMANYCHANNELS(channel) channel + ":You have joined too many channels"
#define STR_ERR_NORECIPIENT(command)     ":No recipient given (" + command + ")";
#define STR_ERR_UNKNOWNCOMMAND(command)  command + " :Unknown command"
#define STR_ERR_NONICKNAMEGIVEN()        ":No nickname given";
// 432 추가해야함  #define STR_ERR_NICKNAMEINUSE(nick)                 nick + "
// :Nickname is already in use";
#define STR_ERR_NICKNAMEINUSE(nick) nick + " :Nickname is already in use";
// 436 추가해야함  #define STR_ERR_NICKNAMEINUSE(nick)                 nick + "
// :Nickname is already in use";
#define STR_ERR_USERNOTINCHANNEL(nick, channel) nick + " " + channel + ":They aren't on that channel";
#define STR_ERR_NOTONCHANNEL(channel)           channel + ":You're not on that channel";
#define STR_ERR_USERONCHANNEL(nick, channel)    nick + " " + channel + ":is already on channel"
// #define STR_ERR_NEEDMOREPARAMS(command)             command + " :Not enough
// parameters"; // 필요 파라미터 이상은 괜찮은듯? 함수로 구현되어있는 매크로
#define STR_ERR_PASSWDMISMATCH()          ":Password incorrect";
#define STR_ERR_CHANNELISFULL(channel)    channel + ":Cannot join channel (+l)";
#define STR_ERR_INVITEONLYCHAN(channel)   channel + ":Cannot join channel (+i)";
#define STR_ERR_BADCHANNELKEY(channel)    channel + ":Cannot join channel (+k)";
#define STR_ERR_CHANOPRIVSNEEDED(channel) channel + ":You're not channel operator";
#define STR_ERR_UNKNOWNMODE(string)             string + " :is unknown mode char to me";
#define ERR_NOTREGISTERED()               ":You have not registered";
// #define STR_ERR_UMODEUNKNOWNFLAG()                    ":Unknown MODE flag";
//  user mode 명령어에서 사용되는 ERR_UMODEUNKNOWNFLAG

// RPL
// #define STR_RPL_UMODEIS(usermodes)                  usermodes;
//  user mode 명령어에서 사용되는 RPL_UMODEIS
// #define STR_RPL_AWAY(nick, message)                 "301" client + " " + nick
// + " :" + message;
//  user mode 명령어가 구현되어야지 사용할 수 있는 RPL_AWAY
#define STR_RPL_CHANNELMODEIS(channel, moderstring) channel + " :+n" + moderstring;
#define STR_RPL_INVITING(channel, client) client + " :" + channel;
#define STR_RPL_CREATIONTIME(channel) channel + " ";
#define STR_RPL_NOTOPIC(channel)                    channel + ":No topic is set";
#define STR_RPL_TOPIC(channel, topic)               channel + ":" + topic;
#define STR_RPL_TOPICWHOTIME(channel, nick, setat)  channel + nick + " " + setat;
#define STR_RPL_NAMREPLY(symbol, channel, nick)     symbol + " " + channel + " :" + nick;
#define STR_RPL_ENDOFNAMES(channel)                 channel + " :End of /NAMES list";

class MsgHandler
{
public:
  static void HandleRequest(Client &clnt);

private:
  enum eNumeric {
    /* NORMAL */
    RPL_WELCOME  = 1,
    RPL_YOURHOST = 2,
    RPL_CREATED  = 3,
    RPL_MYINFO   = 4,
    RPL_ISUPPORT = 5,
    // RPL_UMODEIS       = 221,
    // RPL_AWAY          = 301,
    RPL_CHANNELMODEIS = 324,
    RPL_CREATIONTIME  = 329,
    RPL_NOTOPIC       = 331,
    RPL_TOPIC         = 332,
    RPL_TOPICWHOTIME  = 333,
    RPL_INVITING      = 341,
    RPL_NAMREPLY      = 353,
    RPL_ENDOFNAMES    = 366,
    RPL_MOTD          = 372,
    RPL_MOTDSTART     = 375,
    RPL_ENDOFMOTD     = 376,
    /* ERROR */
    ERR_UNKNOWNERROR     = 400,
    ERR_NOSUCHNICK       = 401,
    ERR_NOSUCHSERVER     = 402,
    ERR_NOSUCHCHANNEL    = 403,
    ERR_TOOMANYCHANNELS  = 405,
    ERR_NORECIPIENT      = 411,
    ERR_UNKNOWNCOMMAND   = 421,
    ERR_NONICKNAMEGIVEN  = 431,
    ERR_ERRONEUSNICKNAME = 432,
    ERR_NICKNAMEINUSE    = 433,
    // ERR_NICKCOLLISION     = 436,
    ERR_USERNOTINCHANNEL  = 441,
    ERR_NOTONCHANNEL      = 442,
    ERR_USERONCHANNEL     = 443,
    ERR_NOTREGISTERED     = 451,
    ERR_NEEDMOREPARAMS    = 461,
    ERR_ALREADYREGISTERED = 462,
    ERR_PASSWDMISMATCH    = 464,
    ERR_CHANNELISFULL     = 471,
    ERR_UNKNOWNMODE       = 472,
    ERR_INVITEONLYCHAN    = 473,
    ERR_BADCHANNELKEY     = 475,
    ERR_CHANOPRIVSNEEDED  = 482
    // ERR_UMODEUNKNOWNFLAG  = 501,
  };
  static void nick(const std::vector<std::string> &str, Client &client);
  static void pass(const std::vector<std::string> &str, Client &client);
  static void user(const std::vector<std::string> &str, Client &client);
  static void kick(const std::vector<std::string> &str, Client &client);
  static void join(const std::vector<std::string> &str, Client &client);
  static void privmsg(const std::vector<std::string> &str, Client &client);
  static void invite(const std::vector<std::string> &str, Client &client);
  static void topic(const std::vector<std::string> &str, Client &client);
  static void mode(const std::vector<std::string> &str, Client &client);
  static void part(const std::vector<std::string> &str, Client &client);
  static void quit(const std::vector<std::string> &str, Client &client);
  // static void connect(const std::vector<std::string> &str, Client &client);
  // static void query(const std::vector<std::string> &str, Client &client);
  // static void names(const std::vector<std::string> &str, Client &client);
  static void pong(const std::vector<std::string> &str, Client &client);
  static void motd(const std::vector<std::string> &str, Client &client);

  static void registerClient(Client &clnt);

  static void commandExec(const std::vector<std::string> &str, Client &clnt);

  static std::vector<std::string> split(const std::string &msg);

  /* Numeric replies */
  static void reply(eNumeric code, Client &clnt, int count, ...);

  static void replyWelcome(std::stringstream &ss, const Client &clnt);
  static void replyYourhost(std::stringstream &ss);
  static void replyCreated(std::stringstream &ss);
  static void replyMyinfo(std::stringstream &ss);
  static void replyISupport(std::stringstream &ss, int count, std::va_list *ap);

  static void replyChannelModeIs(std::stringstream &ss, std::va_list *ap);
  static void replyCreationTime(std::stringstream &ss, std::va_list *ap);
  static void replyNoTopic(std::stringstream &ss, std::va_list *ap);
  static void replyTopic(std::stringstream &ss, std::va_list *ap);
  static void replyTopicwhotime(std::stringstream &ss, std::va_list *ap);
  static void replyNamreply(std::stringstream &ss, std::va_list *ap);
  static void replyEndOfNames(std::stringstream &ss, std::va_list *ap);

  static void replyNotRegistered(std::stringstream &ss);
  static void replyUnknownError(std::stringstream &ss, std::va_list *ap);
  static void replyNoSuchNick(std::stringstream &ss, std::va_list *ap);
  static void replyNoSuchChannel(std::stringstream &ss, std::va_list *ap);
  static void replyTooManyChannel(std::stringstream &ss, std::va_list *ap);
  static void replyNoRecipient(std::stringstream &ss, std::va_list *ap);
  static void replyUnknownCommand(std::stringstream &ss, std::va_list *ap);
  static void replyNicknameInUse(std::stringstream &ss, std::va_list *ap);
  static void replyUserNotInChannel(std::stringstream &ss, std::va_list *ap);
  static void replyNotOnChannel(std::stringstream &ss, std::va_list *ap);
  static void replyUserOnChannel(std::stringstream &ss, std::va_list *ap);
  static void replyNeedMoreParams(std::stringstream &ss, std::va_list *ap);
  static void replyAlreadyRegistered(std::stringstream &ss);
  static void replyPassWordMismatch(std::stringstream &ss);
  static void replyChannelIsFull(std::stringstream &ss, std::va_list *ap);
  static void replyInviteOnlyChan(std::stringstream &ss, std::va_list *ap);
  static void replyBadChannelKey(std::stringstream &ss, std::va_list *ap);
  static void replyChanOprivsNeeded(std::stringstream &ss, std::va_list *ap);
  static void replyUnknownMode(std::stringstream &ss, std::va_list *ap);
  static void replyInviting(std::stringstream &ss, std::va_list *ap);

  static bool isNicknameUnique(const std::string &nick);
  static bool isNicknameValid(const std::string &nick);

  static void sendMOTD(Client &clnt);
};
