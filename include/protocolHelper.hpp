#pragma once

#include <string>
#include <vector>


// Parsing
std::vector<std::string> parseCommand(const std::string &command);

// isValid*
bool isValidNick(const std::string &name);
bool isValidUser(const std::string &name);
bool isValidChannelName(const std::string &name);
bool isValidChannelPassword(const std::string &key);

// Conversion
int returnIntValue(const std::string &str);

