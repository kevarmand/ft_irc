#ifndef UTILS_H
#define UTILS_H

#include "./Channel.hpp"
#include "./Client.hpp"
#include <sys/socket.h>
#include <limits>

bool isValidNick(std::string const & name);
bool isValidUser(std::string const & name);
bool isValidChannelName(std::string const & name);
bool isValidChannelPassword(std::string const & name);
std::vector<std::string> parseCommand(std::string const & command);
bool sendMessage(Client const & user, std::string const & message);
bool sendMessageToUserGroup(std::vector<Client> const & group, std::string const & message);
bool sendMessageToChannel(Client const & client, Channel const & channel, std::string const & type, std::string const & message);
int returnIntValue(const std::string & str);

#endif