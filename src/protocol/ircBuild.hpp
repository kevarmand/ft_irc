#ifndef IRCBUILD_HPP
#define IRCBUILD_HPP

#include <string>

#include "ircReplies.hpp"

class Client;
class Channel;

namespace irc {
	std::string buildNumericFixed(const Client& c, ReplyId id, const std::string& p1, const std::string& p2, const std::string& p3);
	std::string buildNumericTrailing(const Client& c, ReplyId id, const std::string& p1, const std::string& p2, const std::string& p3, const std::string& trailing);
	std::string buildPrivmsgToUser(const Client& from, const Client& to, const std::string& text);
	std::string buildInviteUser(const Client& from, const Client& to, const std::string& channel);

	std::string buildPongMsg(const std::string& token);
	std::string	capTarget(const Client& c);
	std::string	buildCap(const Client& c, const char* subcmd, const std::string& trailing);

	void buildChannelModeIs(const Channel& chan, std::string& modes, std::string& params);

	std::string buildJoinMsg(const Client& client, const Channel& chan);
	std::string buildPartMsg(const Client& client, const Channel& chan, const std::string& reason);
	std::string buildKickMsg(const Client& kicker, const Channel& chan, const std::string& target, const std::string& reason);
	std::string buildModeMsg(const Client& client, const Channel& chan, const std::string& mode, const std::string& arg);
	std::string buildTopicMsg(const Client& client, const Channel& chan, const std::string& topic);
	std::string buildPrivmsgToChannelMsg(const Client& from, const Channel& chan, const std::string& text);
	std::string buildQuitMsg(const Client& quitter, const std::string& reason);
}

#endif