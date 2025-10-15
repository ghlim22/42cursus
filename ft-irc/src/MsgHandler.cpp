#include "MsgHandler.hpp"
#include "Channel.hpp"
#include "Client.hpp"
#include "Server.hpp"
#include "Utils.hpp"
#include "irc.hpp"
#include <cassert>
#include <cctype>
#include <cstdarg>
#include <cstddef>
#include <ctime>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <string>

void MsgHandler::HandleRequest(Client &clnt)
{
  while (clnt.IsConnected() && clnt.GotMessage()) {
    std::vector<std::string> msgVector = split(clnt.PopMessage());
    if (msgVector.empty()) {
      return;
    }
    commandExec(msgVector, clnt);
  }
}

std::vector<std::string> MsgHandler::split(const std::string &input)
{
  std::string            buf;
  std::string            str = input;
  std::string::size_type pos = input.find(':');
  if (pos != std::string::npos) {
    str.erase(pos);
  }

  std::stringstream        ss(str);
  std::vector<std::string> ret;
  while (ss >> buf) {
    ret.push_back(buf);
  }

  if (pos != std::string::npos) {
    ret.push_back(input.substr(pos + 1));
  }

  return ret;
}

void MsgHandler::commandExec(const std::vector<std::string> &str, Client &clnt)
{
  void (*func[])(const std::vector<std::string> &, Client &) = {nick, join, privmsg, kick, invite, topic, mode,
                                                                part, quit, pass,    pong, user,   motd};
  std::string cmd[] = {"NICK", "JOIN", "PRIVMSG", "KICK", "INVITE", "TOPIC", "MODE",
                       "PART", "QUIT", "PASS",    "PING", "USER",   "MOTD"};
  for (size_t idx = 0; idx < sizeof(cmd) / sizeof(std::string); ++idx) {
    // Some commands can be used without parameters.
    if (str[0] == cmd[idx]) {
      if (!(idx == 0 || idx == 8 || idx == 9 || idx == 10 || idx == 11) && !clnt.IsRegistered()) {
        reply(ERR_NOTREGISTERED, clnt, 0);
        return;
      }
      func[idx](str, clnt);
      return;
    }
  }
  if (str[0] != "CAP" && str[0] != "PONG") {
    reply(ERR_UNKNOWNCOMMAND, clnt, 1, str[0].c_str());
    return ;
  }
}

void MsgHandler::pass(const std::vector<std::string> &str, Client &client)
{
  if (client.IsPassed()) {
    reply(ERR_ALREADYREGISTERED, client, 0);
    return;
  }

  if (str.size() < 2) {
    reply(ERR_NEEDMOREPARAMS, client, 1, "PASS");
    return;
  }

  if (str[1] != irc::serverPasswd) {
    reply(ERR_PASSWDMISMATCH, client, 0);
    client.PutIntoSendBuffer("ERROR :Password mismatch\r\n");
    client.SetConnected(false);
    return;
  }

  client.SetPassed(true);
}

bool MsgHandler::isNicknameUnique(const std::string &nick)
{
  std::map<int, Client>::iterator it;
  for (it = irc::clientList.begin(); it != irc::clientList.end(); ++it) {
    if (nick == it->second.GetNickname()) {
      return false;
    }
  }
  return true;
}

bool MsgHandler::isNicknameValid(const std::string &nick)
{
  for (size_t i = 0; i < nick.size(); ++i) {
    switch (nick[i]) {
    case '[':
    case ']':
    case '{':
    case '}':
    case '\\':
    case '|':
      break;
    default:
      if (std::isalnum(nick[i])) {
        break;
      }
      return false;
    }
  }
  return true;
}

void MsgHandler::nick(const std::vector<std::string> &str, Client &client)
{
  if (!client.IsPassed()) {
    client.SetConnected(false);
    return;
  }

  if (str.size() < 2 || str[1].empty()) {
    reply(ERR_NONICKNAMEGIVEN, client, 0);
    return;
  }

  if (!isNicknameUnique(str[1])) {
    reply(ERR_NICKNAMEINUSE, client, 1, str[1].c_str());
    return;
  }

  if (!isNicknameValid(str[1])) {
    reply(ERR_ERRONEUSNICKNAME, client, 1, str[1].c_str());
    return;
  }

  std::string newNick = str[1].substr(0, NICKLEN);
  std::string oldNick = client.IsRegistered() ? client.GetNickname() : newNick;

  /* send reply */
  std::stringstream ss;
  ss << ':' << oldNick << " NICK " << newNick << "\r\n";
  client.PutIntoSendBuffer(ss.str());

  std::map<int, Client *>sendedClient;
  sendedClient.insert(std::make_pair(client.GetFd(), &client));

  std::map<int, Client *>::const_iterator itClientList = client.GetClientList().begin();
  for (; itClientList != client.GetClientList().end(); ++itClientList) {
    itClientList->second->PutIntoSendBuffer(ss.str());
    sendedClient.insert(std::make_pair(itClientList->first, itClientList->second));
  }

  std::map<std::string, Channel *>::const_iterator itChannelList = client.GetChannelList().begin();
  for (; itChannelList != client.GetChannelList().end(); ++itChannelList) {
    std::map<int, Client *>::const_iterator it; 
    for (it = itChannelList->second->GetClientList().begin(); it != itChannelList->second->GetClientList().end(); ++it) {
      std::map<int, Client *>::iterator sended = sendedClient.find(it->first);
      if (sended == sendedClient.end()) {
        it->second->PutIntoSendBuffer(ss.str());
        sendedClient.insert(std::make_pair(it->first, it->second));
      }
    }
  }

  client.SetNickname(newNick);
  if (!client.IsRegistered() && !client.GetUsername().empty()) {
    registerClient(client);
  }
}

void MsgHandler::user(const std::vector<std::string> &str, Client &client)
{
  if (!client.IsPassed()) {
    client.SetConnected(false);
    return;
  }

  if (str.size() < 5 || str[1].empty() || str[4].empty()) {
    reply(ERR_NEEDMOREPARAMS, client, 1, "USER");
    return;
  }

  if (client.IsRegistered()) {
    reply(ERR_ALREADYREGISTERED, client, 0);
    return;
  }

  client.SetUsername(str[1].substr(0, USERLEN));
  client.SetRealname(str[4].substr(0, USERLEN));
  if (!client.GetNickname().empty()) {
    registerClient(client);
  }
}

void MsgHandler::kick(const std::vector<std::string> &str, Client &client)
{
  if (str.size() < 3) {
    reply(ERR_NEEDMOREPARAMS, client, 1, "KICK");
    return;
  }

  std::map<std::string, Channel>::iterator it = irc::channelList.find(str[1]);
  if (it == irc::channelList.end()) {
    reply(ERR_NOSUCHCHANNEL, client, 1, str[1].c_str()); 
    return;
  }

  if (it->second.GetClientList().find(client.GetFd()) == it->second.GetClientList().end()) {
    reply(ERR_NOTONCHANNEL, client, 1, str[1].c_str());
    return;
  }

  if (it->second.GetAdminList().find(client.GetFd()) == it->second.GetAdminList().end()) {
    reply(ERR_CHANOPRIVSNEEDED, client, 1, str[1].c_str());
    return;
  }

  if (Utils::PutNicknameGetClient(str[2]) == NULL)
  {
    reply(ERR_NOSUCHNICK, client, 1, str[2].c_str());
    return;
  }

  if (it->second.GetClientList().find(Utils::PutNicknameGetClient(str[2])->GetFd()) == it->second.GetClientList().end())
  {
    reply(ERR_USERNOTINCHANNEL, client, 2, str[2].c_str(), str[1].c_str());
    return;
  }

  std::stringstream ss;
  ss << ":" << client.GetNickname() << " KICK " << str[1] << " " << str[2];
  if (str.size() > 3)
  {
    ss << " " << str[3];
  }
  ss << "\r\n";
  std::map<int, Client *>::const_iterator itClient = it->second.GetClientList().begin();
  for (; itClient != it->second.GetClientList().end(); ++itClient) {
    itClient->second->PutIntoSendBuffer(ss.str());
  }

  Utils::PutNicknameGetClient(str[2])->SetChannelList(&(it->second), DELETE); // 클라이언트 맵에서 해당 채널 제거
  it->second.SetClientList(Utils::PutNicknameGetClient(str[2]), DELETE); // 채널 맵에서 해당 클라이언트 제거
  it->second.SetAdminList(Utils::PutNicknameGetClient(str[2]), DELETE); // 채널 맵에서 해당 클라이언트 제거

  // 양식 : kick #채널명 사용자 !!"#채널명 파싱 해야 함"!!
}

// 양식 : join #채널명 [key]
void MsgHandler::join(const std::vector<std::string> &str, Client &client)
{
  if (str.size() < 2) {
    reply(ERR_NEEDMOREPARAMS, client, 1, "JOIN");
    return;
  }

  if (str[1][0] != '#') {
    reply(ERR_UNKNOWNERROR, client, 3, "JOIN", str[1].c_str(), "There must be # in front of the channel name.");
    return;
  }

  std::map<std::string, Channel>::iterator it = irc::channelList.find(str[1]);
  if (it == irc::channelList.end()) {
    irc::channelList[str[1]] = Channel(str[1]);
    it                       = irc::channelList.find(str[1]);
    irc::channelList[str[1]].SetAdminList(&client, ADD);
  }

  std::map<int, Client *>::const_iterator itClient = it->second.GetClientList().find(client.GetFd());
  if (itClient != it->second.GetClientList().end()) {
    return;
  }

  if (it->second.GetModeI() == true) {
    if (it->second.GetInviteList().find(client.GetFd()) == it->second.GetInviteList().end()) {
      reply(ERR_INVITEONLYCHAN, client, 1, str[1].c_str());
      return;
    }
  }

  if (it->second.GetModeK() == true) // 해당 채널 비밀번호 모드
  {
    if (str.size() < 3 || it->second.GetKey() != str[2]) {
      reply(ERR_BADCHANNELKEY, client, 1, str[1].c_str());
      return;
    }
  }

  if (it->second.GetModeL() == true) // 해당 채널 인원 제한 모드
  {
    if (it->second.GetClientList().size() >= it->second.GetLimit()) {
      reply(ERR_CHANNELISFULL, client, 1, str[1].c_str());
      return;
    }
  }

  it->second.SetClientList(&client, ADD);    // 채널 맵에서 해당 클라이언트 추가
  it->second.SetInviteList(&client, DELETE); // 해당 채널의 초대목록에서 삭제
  client.SetChannelList(&(it->second), ADD); // 클라이언트 맵에서 해당 채널 추가

  std::stringstream ss;
  ss << ":" << client.GetNickname() << " JOIN :" << str[1] << "\r\n";
  itClient = it->second.GetClientList().begin();
  for (; itClient != it->second.GetClientList().end(); ++itClient) {
    itClient->second->PutIntoSendBuffer(ss.str());
  }

  // 최대 채널 제한이 있다면, 제한보다 넘게 방에 join할 때 ERR_TOOMANYCHANNELS(client.GetNickname(), str[1].c_str())
  ss.str("");
  ss.clear();
  for (std::map<int, Client *>::const_iterator itClient = it->second.GetClientList().begin();
       itClient != it->second.GetClientList().end(); ++itClient) {
    if (it->second.GetAdminList().find(itClient->second->GetFd()) != it->second.GetAdminList().end())
      ss << "@";
    if (itClient->second->GetFd())
      ss << itClient->second->GetNickname() << " ";
  }
  ss << "\r\n";
  reply(RPL_NAMREPLY, client, 3, "=", str[1].c_str(), ss.str().c_str());
  reply(RPL_ENDOFNAMES, client, 1, str[1].c_str());
  // RPL : RPL_TOPIC, RPL_TOPICWHOTIME, RPL_NAMREPLY, RPL_ENDOFNAMES
  // :coco!zamzam@192.168.65.1 JOIN :#BB
}

// 양식 : /msg 사용자 메시지내용'
void MsgHandler::privmsg(const std::vector<std::string> &str, Client &client)
{
  if (str.size() < 3) {
    reply(ERR_NEEDMOREPARAMS, client, 1, "PRIVMSG");
    return;
  }

  if (str[1][0] == '#') {
    std::map<std::string, Channel>::iterator it = irc::channelList.find(str[1]);
    if (it == irc::channelList.end()) {
      reply(ERR_NOSUCHCHANNEL, client, 1, str[1].c_str());
      return;
    }

    std::map<int, Client *>::const_iterator itClient = it->second.GetClientList().find(client.GetFd());
    if (itClient == it->second.GetClientList().end())
    {
      reply(ERR_NOTONCHANNEL, client, 1, client.GetNickname().c_str());
      return ;
    }
    std::stringstream ss;
    ss << ':' << client.GetNickname() << " PRIVMSG " << str[1] << " :" << str[2] << "\r\n";
    std::map<int, Client *>::const_iterator itClientList = it->second.GetClientList().begin();
    for (; itClientList != it->second.GetClientList().end(); ++itClientList) {
      if (itClientList->second->GetNickname() == client.GetNickname())
        continue;
      itClientList->second->PutIntoSendBuffer(ss.str());
    }
  }
  else
  {
    if (Utils::PutNicknameGetClient(str[1]) == NULL)
    {
      reply(ERR_NOSUCHNICK, client, 1, str[1].c_str());
      return;
    }

    std::map<int, Client *>::const_iterator itClient = client.GetClientList().find(Utils::PutNicknameGetClient(str[1])->GetFd());
    if (itClient == client.GetClientList().end())
    {
      client.SetClientList(Utils::PutNicknameGetClient(str[1]), ADD);
      Utils::PutNicknameGetClient(str[1])->SetClientList(&client, ADD);
    }

    std::stringstream ss;
    ss << ':' << client.GetNickname() << " PRIVMSG " << str[1] << " :" << str[2] << "\r\n";
    Utils::PutNicknameGetClient(str[1])->PutIntoSendBuffer(ss.str());
  }
}

void MsgHandler::invite(const std::vector<std::string> &str, Client &client)
{
  if (str.size() < 3) {
    reply(ERR_NEEDMOREPARAMS, client, 1, "INVITE");
    return;
  }
  std::map<std::string, Channel>::iterator it = irc::channelList.find(str[2]);
  if (it == irc::channelList.end()) {
    reply(ERR_NOSUCHCHANNEL, client, 1, str[2].c_str());
    return;
  }

  std::map<int, Client *>::const_iterator itClient = it->second.GetClientList().find(client.GetFd());
  if (itClient == it->second.GetClientList().end()) {
    reply(ERR_NOTONCHANNEL, client, 1, client.GetNickname().c_str());
    return;
  }

  itClient = it->second.GetAdminList().find(client.GetFd());
  if (itClient == it->second.GetAdminList().end()) {
    reply(ERR_CHANOPRIVSNEEDED, client, 1, client.GetNickname().c_str());
    return;
  }

  if (Utils::PutNicknameGetClient(str[1]) == NULL)
  {
    reply(ERR_NOSUCHNICK, client, 1, str[1].c_str());
    return;
  }

  itClient = it->second.GetClientList().find(Utils::PutNicknameGetClient(str[1])->GetFd());
  if (itClient != it->second.GetClientList().end()) {
    reply(ERR_USERONCHANNEL, client, 2, str[1].c_str(), str[2].c_str());
    return;
  }

  it->second.SetInviteList(Utils::PutNicknameGetClient(str[1]), ADD);

  std::stringstream ss;
  ss << ":" << client.GetNickname() << " INVITE " << str[1] << " :" << str[2] << "\r\n";
  Utils::PutNicknameGetClient(str[1])->PutIntoSendBuffer(ss.str());
  ss.str("");
  ss.clear();

  ss << ":" << SERVER_NAME << " NOTICE " << str[2] << ":*** " << client.GetNickname() << " invited " << str[1]
     << " into the channel\r\n";
  for (std::map<int, Client *>::const_iterator itClient = it->second.GetClientList().begin();
       itClient != it->second.GetClientList().end(); ++itClient) {
    if (itClient->second->GetNickname() == client.GetNickname()) {
      reply(RPL_INVITING, client, 2, str[2].c_str(), str[1].c_str());
    } else {
      itClient->second->PutIntoSendBuffer(ss.str());
    }
  }
}

void MsgHandler::topic(const std::vector<std::string> &str, Client &client)
{
  if (str.size() < 2) {
    reply(ERR_NEEDMOREPARAMS, client, 1, "TOPIC");
    return;
  }
  std::map<std::string, Channel>::iterator it = irc::channelList.find(str[1]);
  if (it == irc::channelList.end()) {
    reply(ERR_NOSUCHCHANNEL, client, 1, str[1].c_str());
    return;
  }

  if (it->second.GetClientList().find(client.GetFd()) == it->second.GetClientList().end()) {
    reply(ERR_NOTONCHANNEL, client, 1, str[1].c_str());
    return;
  }

  if (str.size() == 2)
  {
    if (it->second.GetTopic().empty()) {
      reply(RPL_NOTOPIC, client, 1, str[1].c_str());
      return;
    } else {
      reply(RPL_TOPIC, client, 2, str[1].c_str(), it->second.GetTopic().c_str());
      return ;
    }
  } else // 주제 설정
  {
    if (it->second.GetModeT() == true) // mode -t 옵션에 따라서 사용자 범위 다름
    {
      if (it->second.GetAdminList().find(client.GetFd()) == it->second.GetAdminList().end()) {
        reply(ERR_CHANOPRIVSNEEDED, client, 1, str[1].c_str());
        return;
      }
    }

    if (str[2].empty())
    {
      reply(ERR_UNKNOWNERROR, client, 3, "TOPIC", client.GetNickname().c_str(), "Wrong format.");
      return ;
    }
    it->second.SetTopic(str[2]);
    // nick!user@unused TOPIC channel :topic
    // 명령어 보낸 클라이언트 포함 채널 내 모든 클라이언트에게 보내야함
    std::stringstream ss;
    ss << client.GetNickname() << " TOPIC " << str[1] << " :" << str[2] << "\r\n";

    std::map<int, Client *>::const_iterator itClientList = it->second.GetClientList().begin();
    for (; itClientList != it->second.GetClientList().end(); ++itClientList) {
      itClientList->second->PutIntoSendBuffer(ss.str());
    }
  }
}

void MsgHandler::mode(const std::vector<std::string> &str, Client &client)
{
  if (str.size() < 2) {
    reply(ERR_NEEDMOREPARAMS, client, 1, "MODE");
    return;
  }

  std::map<std::string, Channel>::iterator it = irc::channelList.find(str[1]);
  if (it == irc::channelList.end()) {
    reply(ERR_NOSUCHCHANNEL, client, 1, str[1].c_str());
    return;
  }

  if (it->second.GetClientList().find(client.GetFd()) == it->second.GetClientList().end())
  {
    reply(ERR_NOTONCHANNEL, client, 1, str[1].c_str());
    return;
  }

  if (str.size() == 2) {
    if (it->second.GetModeT() == true) {
      reply(RPL_CHANNELMODEIS, client, 2, str[1].c_str(), "t");
    } else {
      reply(RPL_CHANNELMODEIS, client, 2, str[1].c_str(), "");
    }
    reply(RPL_CREATIONTIME, client, 2, str[1].c_str(), it->second.GetCreatedTime());
    return;
  }

  std::map<int, Client *>::const_iterator iter = it->second.GetAdminList().find(client.GetFd());
  if (iter == it->second.GetAdminList().end()) {
    reply(ERR_CHANOPRIVSNEEDED, client, 1, str[1].c_str());
    return;
  }

  if (str[2].empty() || (str[2][0] != '-' && str[2][0] != '+')) {
    reply(ERR_UNKNOWNMODE, client, 1, str[2].c_str());
    return;
  }

  bool bFlag;
  if (str[2][0] == '+') {
    bFlag = true;
  } else if (str[2][0] == '-') {
    bFlag = false;
  }

  if (str[2][1] == 'i' && str.size() == 3) {
    it->second.SetModeI(bFlag);
  } else if (str[2][1] == 't' && str.size() == 3) {
    it->second.SetModeT(bFlag);
  } else if (str[2][1] == 'k') {
    if (bFlag == true && str.size() == 4 && !str[3].empty()) {
      it->second.SetKey(str[3]);
      it->second.SetModeK(bFlag);
    } else if (bFlag == false && str.size() == 3) {
      it->second.SetModeK(bFlag);
    } else {
      reply(ERR_UNKNOWNERROR, client, 3, "MODE", client.GetNickname().c_str(), "Wrong format.");
      return;
    }
  } else if (str[2][1] == 'o' && str.size() == 4) {
    if (bFlag == true && client.GetNickname() == str[3])
    {
      return;
    }

    if (str[3].empty() || Utils::PutNicknameGetClient(str[3]) == NULL)
    {
      reply(ERR_NOSUCHNICK, client, 1, str[3].c_str());
      return;
    }

    if (it->second.GetClientList().find(Utils::PutNicknameGetClient(str[3])->GetFd()) == it->second.GetClientList().end())
    {
      reply(ERR_NOTONCHANNEL, client, 1, str[3].c_str());
      return;
    }


    if (bFlag == true) {
      it->second.SetAdminList(Utils::PutNicknameGetClient(str[3]), ADD);
    } else 
    {
      it->second.SetAdminList(Utils::PutNicknameGetClient(str[3]), DELETE);
    }
  } 
  else if (str[2][1] == 'l') 
  {
    if (bFlag == true && str.size() == 4 && !str[3].empty()) {
      int i = atoi(str[3].c_str());

      std::stringstream ss;
      ss << i;
      if (ss.str() != str[3]) {
        reply(ERR_UNKNOWNERROR, client, 3, "MODE", client.GetNickname().c_str(), "Wrong format.");
        return; // 숫자가 아닌 값
      }
      it->second.SetLimit(i);
      it->second.SetModeL(bFlag);
    } else if (bFlag == false && str.size() == 3) {
      it->second.SetModeL(bFlag);
    } else {
      reply(ERR_UNKNOWNERROR, client, 3, "MODE", client.GetNickname().c_str(), "Wrong format.");
      return;
    }
  } else {
    reply(ERR_UNKNOWNERROR, client, 3, "MODE", client.GetNickname().c_str(), "Wrong format.");
    return ;
  }
  std::stringstream ss;
  ss << ':' << client.GetNickname() << " MODE " << str[1] << " " << str[2];
  if (str[2][1] == 'o')
	ss << " :" << str[3];
  ss << "\r\n";
  std::map<int, Client *>::const_iterator itClientList = it->second.GetClientList().begin();
  for (; itClientList != it->second.GetClientList().end(); ++itClientList) {
    itClientList->second->PutIntoSendBuffer(ss.str());
  }

  // i: 초대 전용 채널 설정/해제
  // t: 채널의 TOPIC 명령을 채널 운영자에게 제한 설정/해제
  // k: 채널 키(암호) 설정/해제
  // o: 채널 운영자 권한 부여/해제
  // l: 사용자 제한 설정/해제 - 최대 인원)
  // 채널 모드 변경
  // 양식 : mode #채널 +-opt

  // RPL : RPL_UMODEIS  RPL_CHANNELMODEIS RPL_CREATIONTIME
}

void MsgHandler::part(const std::vector<std::string> &str, Client &client)
{
  if (str.size() < 2) {
    reply(ERR_NEEDMOREPARAMS, client, 1, "PART");
    return;
  }

  std::map<std::string, Channel>::iterator it = irc::channelList.find(str[1]);
  if (it == irc::channelList.end()) {
    reply(ERR_NOSUCHCHANNEL, client, 1, str[1].c_str());
    return;
  }
  std::map<int, Client *>::const_iterator itClient = it->second.GetClientList().find(client.GetFd());
  if (itClient == it->second.GetClientList().end()) {
    reply(ERR_NOTONCHANNEL, client, 1, str[1].c_str());
    return;
  }

  std::stringstream ss;
  ss << ':' << client.GetNickname() << " PART :" << str[1];
  if (str.size() > 2 && !str[2].empty())
  {
    ss << " :" << str[2];
  }
  ss << "\r\n";

  std::map<int, Client *>::const_iterator itClientList = it->second.GetClientList().begin();
  for (; itClientList != it->second.GetClientList().end(); ++itClientList) {
    itClientList->second->PutIntoSendBuffer(ss.str());
  }

  client.SetChannelList(&(irc::channelList[str[1]]), DELETE); // 클라이언트 맵에서 해당 채널 제거
  it->second.SetClientList(&client, DELETE);                  // 채널 맵에서 해당 클라이언트 제거
  it->second.SetAdminList(&client, DELETE);                  // 채널 맵에서 해당 클라이언트 제거

  if (it->second.GetClientList().size() == 0)
  {
	  irc::channelList.erase(it->second.GetName());
  }
}

void MsgHandler::quit(const std::vector<std::string> &str, Client &client)
{
  std::stringstream ss;

  if (str.size() > 1)
  {
    client.SetQuitmessage(str[1]);
  }
  ss << "ERROR :Closing link: " << client.GetNickname() << " [Quit: " << client.GetQuitMessage() << "]\r\n";
  client.PutIntoSendBuffer(ss.str());
  client.SetConnected(false);
  // irc 서버 접속 종료
}

void MsgHandler::pong(const std::vector<std::string> &str, Client &client)
{
  if (str.size() < 2) {
    reply(ERR_NEEDMOREPARAMS, client, 1, "PONG");
    return;
  }
  if (str.size() != 2) {
  }
  std::cout << "PONG" << std::endl;
  std::string reply = "PONG " + str[1] + "\r\n";
  client.PutIntoSendBuffer(reply);
}

void MsgHandler::motd(const std::vector<std::string> &str, Client &client)
{
  (void)str;
  sendMOTD(client);
}

void MsgHandler::registerClient(Client &clnt)
{
  clnt.SetRegistered(true);

  reply(RPL_WELCOME, clnt, 0);
  reply(RPL_YOURHOST, clnt, 0);
  reply(RPL_CREATED, clnt, 0);
  reply(RPL_MYINFO, clnt, 0);
  reply(RPL_ISUPPORT, clnt, 1, "CASEMAPPING=ascii");
  sendMOTD(clnt);
}

/*
code: reply code
clnt: target
count: # of additional parameters
*/
void MsgHandler::reply(eNumeric code, Client &clnt, int count, ...)
{
  std::va_list      ap;
  std::stringstream ss;

  ss << ':' << SERVER_NAME << ' ' << std::setw(3) << std::setfill('0') << code << ' ' << clnt.GetNickname() << ' ';

  va_start(ap, count);
  switch (code) {
  case RPL_WELCOME:
    replyWelcome(ss, clnt);
    break;
  case RPL_YOURHOST:
    replyYourhost(ss);
    break;
  case RPL_CREATED:
    replyCreated(ss);
    break;
  case RPL_MYINFO:
    replyMyinfo(ss);
    break;
  case RPL_ISUPPORT:
    replyISupport(ss, count, &ap);
    break;
  case RPL_CHANNELMODEIS:
    replyChannelModeIs(ss, &ap);
    break;
  case RPL_CREATIONTIME:
    replyCreationTime(ss, &ap);
    break;
  case RPL_NOTOPIC:
    replyNoTopic(ss, &ap);
    break;
  case RPL_TOPIC:
    replyTopic(ss, &ap);
    break;
  case RPL_TOPICWHOTIME:
    replyTopicwhotime(ss, &ap);
    break;
  case RPL_NAMREPLY:
    replyNamreply(ss, &ap);
    break;
  case RPL_ENDOFNAMES:
    replyEndOfNames(ss, &ap);
    break;
  case RPL_MOTD:
    ss << ':' << va_arg(ap, char *);
    break;
  case RPL_MOTDSTART:
    ss << ":- " << SERVER_NAME << " Message of the day - ";
    break;
  case RPL_ENDOFMOTD:
    ss << ":End of /MOTD command.";
    break;
  case ERR_UNKNOWNERROR:
    replyUnknownError(ss, &ap);
    break;
  case RPL_INVITING:
    replyInviting(ss, &ap);
    break;
  case ERR_NOSUCHNICK:
    replyNoSuchNick(ss, &ap);
    break;
  case ERR_NOSUCHSERVER:
    ss << STR_ERR_NOSUCHSERVER(SERVER_NAME);
    break;
  case ERR_NOSUCHCHANNEL:
    replyNoSuchChannel(ss, &ap);
    break;
  case ERR_TOOMANYCHANNELS:
    replyTooManyChannel(ss, &ap);
    break;
  case ERR_NORECIPIENT:
    replyNoRecipient(ss, &ap);
    break;
  case ERR_UNKNOWNCOMMAND:
    replyUnknownCommand(ss, &ap);
    break;
  case ERR_NONICKNAMEGIVEN:
    ss << STR_ERR_NONICKNAMEGIVEN();
    break;
  case ERR_ERRONEUSNICKNAME:
    ss << va_arg(ap, char *) << " :Erroneus nickname";
    break;
  case ERR_NICKNAMEINUSE:
    replyNicknameInUse(ss, &ap);
    break;
    // ERR_NICKCOLLISION     = 436,
  case ERR_USERNOTINCHANNEL:
    replyUserNotInChannel(ss, &ap);
    break;
  case ERR_NOTONCHANNEL:
    replyNotOnChannel(ss, &ap);
    break;
  case ERR_USERONCHANNEL:
    replyUserOnChannel(ss, &ap);
    break;
  case ERR_NEEDMOREPARAMS:
    replyNeedMoreParams(ss, &ap);
    break;
  case ERR_ALREADYREGISTERED:
    replyAlreadyRegistered(ss);
    break;
  case ERR_PASSWDMISMATCH:
    replyPassWordMismatch(ss);
    break;
  case ERR_NOTREGISTERED:
    replyNotRegistered(ss);
    break;
  case ERR_CHANNELISFULL:
    replyChannelIsFull(ss, &ap);
    break;
  case ERR_INVITEONLYCHAN:
    replyInviteOnlyChan(ss, &ap);
    break;
  case ERR_BADCHANNELKEY:
    replyBadChannelKey(ss, &ap);
    break;
  case ERR_CHANOPRIVSNEEDED:
    replyChanOprivsNeeded(ss, &ap);
    break;
  case ERR_UNKNOWNMODE:
    replyUnknownMode(ss, &ap);
    break;

  default:
    std::cerr << "Unknown numeric: " << std::setw(3) << std::setfill('0') << code << std::endl;
    assert(false);
    break;
  }
  va_end(ap);
  ss << "\r\n";
  clnt.PutIntoSendBuffer(ss.str());
}

// RPL_WELCOME 001
void MsgHandler::replyWelcome(std::stringstream &ss, const Client &clnt)
{
  ss << ":Welcome to the " << NETWORK_NAME << " Network, " << clnt.GetNickname() << "!";
}

// RPL_YOURHOST 002
void MsgHandler::replyYourhost(std::stringstream &ss)
{
  ss << ":Your host is " << SERVER_NAME << ", running " << VERSION;
}

// RPL_CREATED 003
void MsgHandler::replyCreated(std::stringstream &ss)
{
  ss << ":This server was created ";
  std::tm *tm = std::localtime(&irc::createdTime);
  if (tm == NULL) {
    return;
  }
  std::string timeStr(std::asctime(tm));
  timeStr.erase(timeStr.size() - 1, 1);
  ss << timeStr;
}

// RPL_MYINFO 004
// :irc.local 004 jikang2 irc.local InspIRCd-3 iosw biklmnopstv :bklov
void MsgHandler::replyMyinfo(std::stringstream &ss)
{
  ss << SERVER_NAME << ' ' << VERSION << ' ' << AVAILABLE_USER_MODES << ' ' << AVAILABLE_CHANNEL_MODES;
}

// RPL_ISUPPORT
// :irc.local 005 jikang2 AWAYLEN=200 CASEMAPPING=rfc1459 CHANLIMIT=#:20
// CHANMODES=b,k,l,imnpst CHANNELLEN=64 CHANTYPES=# ELIST=CMNTU HOSTLEN=64
// KEYLEN=32 KICKLEN=255 LINELEN=512 MAXLIST=b:100 :are supported by this server
void MsgHandler::replyISupport(std::stringstream &ss, int count, std::va_list *ap)
{
  for (int i = 0; i < count; ++i) {
    ss << va_arg(*ap, char *) << ' ';
  }
  ss << ":are supported by this server";
}

void MsgHandler::replyChannelModeIs(std::stringstream &ss, std::va_list *ap)
{
  std::string s1 = va_arg(*ap, char *);
  std::string s2 = va_arg(*ap, char *);
  ss << STR_RPL_CHANNELMODEIS(s1, s2);
}

void MsgHandler::replyCreationTime(std::stringstream &ss, std::va_list *ap)
{
  std::string s1 = va_arg(*ap, char *);
  ss << STR_RPL_CREATIONTIME(s1);
  ss << va_arg(*ap, time_t);
}

void MsgHandler::replyNoTopic(std::stringstream &ss, std::va_list *ap)
{
  std::string s1 = va_arg(*ap, char *);
  ss << STR_RPL_NOTOPIC(s1);
}

void MsgHandler::replyTopic(std::stringstream &ss, std::va_list *ap)
{
  std::string s1 = va_arg(*ap, char *);
  std::string s2 = va_arg(*ap, char *);
  ss << STR_RPL_TOPIC(s1, s2);
}

void MsgHandler::replyTopicwhotime(std::stringstream &ss, std::va_list *ap)
{
  std::string s1 = va_arg(*ap, char *);
  std::string s2 = va_arg(*ap, char *);
  std::string s3 = va_arg(*ap, char *);
  ss << STR_RPL_TOPICWHOTIME(s1, s2, s3);
}

void MsgHandler::replyNamreply(std::stringstream &ss, std::va_list *ap)
{
  std::string s1 = va_arg(*ap, char *);
  std::string s2 = va_arg(*ap, char *);
  std::string s3 = va_arg(*ap, char *);
  ss << STR_RPL_NAMREPLY(s1, s2, s3);
}

void MsgHandler::replyEndOfNames(std::stringstream &ss, std::va_list *ap)
{
  std::string s1 = va_arg(*ap, char *);
  ss << STR_RPL_ENDOFNAMES(s1);
}

void MsgHandler::replyUnknownError(std::stringstream &ss, std::va_list *ap)
{
  std::string s1 = va_arg(*ap, char *);
  std::string s2 = va_arg(*ap, char *);
  std::string s3 = va_arg(*ap, char *);
  ss << STR_ERR_UNKNOWNERROR(s1, s2, s3);
}

void MsgHandler::replyNoSuchNick(std::stringstream &ss, std::va_list *ap)
{
  std::string s1 = va_arg(*ap, char *);
  ss << STR_ERR_NOSUCHNICK(s1);
}

void MsgHandler::replyNoSuchChannel(std::stringstream &ss, std::va_list *ap)
{
  std::string s1 = va_arg(*ap, char *);
  ss << STR_ERR_NOSUCHCHANNEL(s1);
}

void MsgHandler::replyTooManyChannel(std::stringstream &ss, std::va_list *ap)
{
  std::string s1 = va_arg(*ap, char *);
  ss << STR_ERR_TOOMANYCHANNELS(s1);
}

void MsgHandler::replyNoRecipient(std::stringstream &ss, std::va_list *ap)
{
  std::string s1 = va_arg(*ap, char *);
  ss << STR_ERR_NORECIPIENT(s1);
}

void MsgHandler::replyUnknownCommand(std::stringstream &ss, std::va_list *ap)
{
  std::string s1 = va_arg(*ap, char *);
  ss << STR_ERR_UNKNOWNCOMMAND(s1);
}

void MsgHandler::replyNicknameInUse(std::stringstream &ss, std::va_list *ap)
{
  std::string s1 = va_arg(*ap, char *);
  ss << STR_ERR_NICKNAMEINUSE(s1);
}

void MsgHandler::replyUserNotInChannel(std::stringstream &ss, std::va_list *ap)
{
  std::string s1 = va_arg(*ap, char *);
  std::string s2 = va_arg(*ap, char *);
  ss << STR_ERR_USERNOTINCHANNEL(s1, s2);
}

void MsgHandler::replyNotOnChannel(std::stringstream &ss, std::va_list *ap)
{
  std::string s1 = va_arg(*ap, char *);
  ss << STR_ERR_NOTONCHANNEL(s1);
}

void MsgHandler::replyUserOnChannel(std::stringstream &ss, std::va_list *ap)
{
  std::string s1 = va_arg(*ap, char *);
  std::string s2 = va_arg(*ap, char *);
  ss << STR_ERR_USERONCHANNEL(s1, s2);
}

void MsgHandler::replyNeedMoreParams(std::stringstream &ss, std::va_list *ap)
{
  ss << va_arg(*ap, char *) << " :Not enough parameters";
}

void MsgHandler::replyAlreadyRegistered(std::stringstream &ss) { ss << ":You may not reregister"; }

void MsgHandler::replyPassWordMismatch(std::stringstream &ss) { ss << ":Password incorrect"; }

void MsgHandler::replyNotRegistered(std::stringstream &ss) { ss << ERR_NOTREGISTERED(); }

void MsgHandler::replyChannelIsFull(std::stringstream &ss, std::va_list *ap)
{
  std::string s1 = va_arg(*ap, char *);
  ss << STR_ERR_CHANNELISFULL(s1);
}

void MsgHandler::replyInviteOnlyChan(std::stringstream &ss, std::va_list *ap)
{
  std::string s1 = va_arg(*ap, char *);
  ss << STR_ERR_INVITEONLYCHAN(s1);
}

void MsgHandler::replyBadChannelKey(std::stringstream &ss, std::va_list *ap)
{
  std::string s1 = va_arg(*ap, char *);
  ss << STR_ERR_BADCHANNELKEY(s1);
}

void MsgHandler::replyChanOprivsNeeded(std::stringstream &ss, std::va_list *ap)
{
  std::string s1 = va_arg(*ap, char *);
  ss << STR_ERR_CHANOPRIVSNEEDED(s1);
}

void MsgHandler::replyUnknownMode(std::stringstream &ss, std::va_list *ap)
{
  std::string s1 = va_arg(*ap, char *);
  ss << STR_ERR_UNKNOWNMODE(s1);
}

void MsgHandler::replyInviting(std::stringstream &ss, std::va_list *ap)
{
  std::string s1 = va_arg(*ap, char *);
  std::string s2 = va_arg(*ap, char *);
  ss << STR_RPL_INVITING(s1, s2);
}

void MsgHandler::sendMOTD(Client &clnt)
{
  reply(RPL_MOTDSTART, clnt, 0);
  reply(RPL_MOTD, clnt, 1, "════════════════════════════════════");
  reply(RPL_MOTD, clnt, 1, "███████╗████████╗██╗██████╗  ██████╗");
  reply(RPL_MOTD, clnt, 1, "██╔════╝╚══██╔══╝██║██╔══██╗██╔════╝");
  reply(RPL_MOTD, clnt, 1, "█████╗     ██║   ██║██████╔╝██║     ");
  reply(RPL_MOTD, clnt, 1, "██╔══╝     ██║   ██║██╔══██╗██║     ");
  reply(RPL_MOTD, clnt, 1, "██║        ██║   ██║██║  ██║╚██████╗");
  reply(RPL_MOTD, clnt, 1, "╚═╝        ╚═╝   ╚═╝╚═╝  ╚═╝ ╚═════╝");
  reply(RPL_MOTD, clnt, 1, "════════════════════════════════════");
  reply(RPL_ENDOFMOTD, clnt, 0);
}
