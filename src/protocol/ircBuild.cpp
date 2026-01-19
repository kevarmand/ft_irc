/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ircBuild.cpp                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: you <you@you.42.fr>                          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/18 00:00:00 by you               #+#    #+#             */
/*   Updated: 2026/01/18 00:00:00 by you              ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ircReplies.hpp"
#include "Client.hpp"
#include "Channel.hpp"
#include <sstream>

namespace irc {

struct ReplySpec {
	int         code;
	const char* trailing;
};

static const ReplySpec g_specs[REPLY_ID_COUNT] = {
	/* ==================== ERR_* ==================== */
	/* ERR_NOSUCHNICK */        { 401, "No such nick/channel" },
	/* ERR_NOSUCHSERVER */      { 402, "No such server" },
	/* ERR_NOSUCHCHANNEL */     { 403, "No such channel" },
	/* ERR_CANNOTSENDTOCHAN */  { 404, "Cannot send to channel" },
	/* ERR_NOORIGIN */          { 409, "No origin specified" },
	/* ERR_NORECIPIENT */       { 411, "No recipient given (PRIVMSG)" },
	/* ERR_NOTEXTTOSEND */      { 412, "No text to send" },
	/* ERR_UNKNOWNCOMMAND */    { 421, "Unknown command" },
	/* ERR_NONICKNAMEGIVEN */   { 431, "No nickname given" },
	/* ERR_ERRONEUSNICKNAME */  { 432, "Erroneous nickname" },
	/* ERR_NICKNAMEINUSE */     { 433, "Nickname in use" },
	/* ERR_USERNOTINCHANNEL */  { 441, "They aren't on that channel" },
	/* ERR_NOTONCHANNEL */      { 442, "You're not on that channel" },
	/* ERR_USERONCHANNEL */     { 443, "is already on channel" },
	/* ERR_NOTREGISTERED */     { 451, "You have not registered" },
	/* ERR_NEEDMOREPARAMS */    { 461, "Not enough parameters" },
	/* ERR_ALREADYREGISTRED */  { 462, "You may not reregister" },
	/* ERR_PASSWDMISMATCH */    { 464, "Password incorrect" },
	/* ERR_CHANNELISFULL */     { 471, "Cannot join channel (+l)" },
	/* ERR_UNKNOWNMODE */       { 472, "is unknown mode char to me" },
	/* ERR_INVITEONLYCHAN */    { 473, "Cannot join channel (+i)" },
	/* ERR_BADCHANNELKEY */     { 475, "Cannot join channel (+k)" },
	/* ERR_BADCHANMASK */       { 476, "Bad Channel Mask" },
	/* ERR_CHANOPRIVSNEEDED */  { 482, "You're not channel operator" },

	/* ==================== RPL_* ==================== */
	/* RPL_WELCOME */           { 1,   "Welcome to the IRC network" },
	/* RPL_CHANNELMODEIS */     { 324, "" },
	/* RPL_NOTOPIC */           { 331, "No topic is set" },
	/* RPL_TOPIC */             { 332, "" },
	/* RPL_INVITING */          { 341, "" },
	/* RPL_NAMREPLY */          { 353, "" },
	/* RPL_ENDOFNAMES */        { 366, "End of /NAMES list" }
};

static std::string code3(int code) {
	std::ostringstream oss;

	if (code < 10)
		oss << "00";
	else if (code < 100)
		oss << "0";
	oss << code;
	return oss.str();
}

static std::string targetOf(const Client& c) {
	const std::string& nick = c.getNickname();

	if (nick.empty())
		return "*";
	return nick;
}

static void appendOne(std::string& msg, const std::string& p) {
	if (!p.empty()) {
		msg += " ";
		msg += p;
	}
}

static std::string buildNumericPrefix(const Client& c, int code) {
	std::string msg;

	msg += ":";
	msg += serverName();
	msg += " ";
	msg += code3(code);
	msg += " ";
	msg += targetOf(c);
	return msg;
}

static std::string buildSourcePrefix(const Client& c) {
	std::string msg;

	msg += ":";
	msg += c.getNickname();
	if (!c.getUsername().empty()) {
		msg += "!";
		msg += c.getUsername();
		msg += "@";
		msg += serverName();
	}
	return msg;
}

static std::string buildNumericCore(const Client& c, ReplyId id, const std::string& p1, const std::string& p2, const std::string& p3, const std::string* trailingOverride) {
	const ReplySpec& sp = g_specs[id];
	std::string msg = buildNumericPrefix(c, sp.code);

	appendOne(msg, p1);
	appendOne(msg, p2);
	appendOne(msg, p3);
	if (trailingOverride) {
		msg += " :";
		msg += *trailingOverride;
	} else if (sp.trailing && sp.trailing[0] != '\0') {
		msg += " :";
		msg += sp.trailing;
	}
	return msg;
}

/* Builders (exported, but not in the public header) */

std::string buildNumericFixed(const Client& c, ReplyId id, const std::string& p1, const std::string& p2, const std::string& p3) {
	return buildNumericCore(c, id, p1, p2, p3, 0);
}

std::string buildNumericTrailing(const Client& c, ReplyId id, const std::string& p1, const std::string& p2, const std::string& p3, const std::string& trailing) {
	return buildNumericCore(c, id, p1, p2, p3, &trailing);
}

std::string buildPrivmsgToUser(const Client& from, const Client& to, const std::string& text) {
	std::string msg;

	msg += buildSourcePrefix(from);
	msg += " PRIVMSG ";
	msg += to.getNickname();
	msg += " :";
	msg += text;
	return msg;
}

std::string buildInviteUser(const Client& from, const Client& to, const std::string& channel) {
	std::string msg;

	msg += buildSourcePrefix(from);
	msg += " INVITE ";
	msg += to.getNickname();
	msg += " :";
	msg += channel;
	return msg;
}


std::string buildJoinMsg(const Client& client, const Channel& chan) {
	std::string msg;

	msg += irc::buildSourcePrefix(client);
	msg += " JOIN ";
	msg += chan.getName();
	return msg;
}

std::string buildPartMsg(const Client& client, const Channel& chan, const std::string& reason) {
	std::string msg;

	msg += irc::buildSourcePrefix(client);
	msg += " PART ";
	msg += chan.getName();
	if (!reason.empty()) {
		msg += " :";
		msg += reason;
	}
	return msg;
}

std::string buildKickMsg(const Client& kicker, const Channel& chan, const std::string& target, const std::string& reason) {
	std::string msg;

	msg += irc::buildSourcePrefix(kicker);
	msg += " KICK ";
	msg += chan.getName();
	msg += " ";
	msg += target;
	if (!reason.empty()) {
		msg += " :";
		msg += reason;
	}
	return msg;
}

std::string buildModeMsg(const Client& client, const Channel& chan, const std::string& mode, const std::string& arg) {
	std::string msg;

	msg += irc::buildSourcePrefix(client);
	msg += " MODE ";
	msg += chan.getName();
	msg += " ";
	msg += mode;
	if (!arg.empty()) {
		msg += " ";
		msg += arg;
	}
	return msg;
}

std::string buildTopicMsg(const Client& client, const Channel& chan, const std::string& topic) {
	std::string msg;

	msg += irc::buildSourcePrefix(client);
	msg += " TOPIC ";
	msg += chan.getName();
	msg += " :";
	msg += topic;
	return msg;
}

std::string buildPrivmsgToChannelMsg(const Client& from, const Channel& chan, const std::string& text) {
	std::string msg;

	msg += irc::buildSourcePrefix(from);
	msg += " PRIVMSG ";
	msg += chan.getName();
	msg += " :";
	msg += text;
	return msg;
}

std::string buildQuitMsg(const Client& quitter, const std::string& reason) {
	std::string msg;

	msg += irc::buildSourcePrefix(quitter);
	msg += " QUIT :";
	if (!reason.empty())
		msg += reason;
	else
		msg += "Client disconnected";
	return msg;
}


std::string buildPongMsg(const std::string& token) {
	std::string msg;

	msg += ":";
	msg += serverName();
	msg += " PONG ";
	msg += serverName();
	if (!token.empty()) {
		msg += " :";
		msg += token;
	}
	return msg;
}

std::string	capTarget(const Client& c) {
	const std::string& nick = c.getNickname();

	if (nick.empty())
		return "*";
	return nick;
}

std::string	buildCap(const Client& c, const char* subcmd, const std::string& trailing) {
	std::string msg;

	msg += ":";
	msg += serverName();
	msg += " CAP ";
	msg += capTarget(c);
	msg += " ";
	msg += subcmd;
	msg += " :";
	msg += trailing;
	return msg;
}

void buildChannelModeIs(const Channel& chan, std::string& modes, std::string& params)
{
	std::ostringstream oss;

	modes = "+";
	params.clear();

	if (chan.getInviteOnly())
		modes += "i";
	if (chan.getTopicRestriction())
		modes += "t";
	if (chan.getPasswordRequired())
		modes += "k";
	if (chan.getIsLimit())
		modes += "l";

	if (chan.getPasswordRequired())
	{
		if (!params.empty())
			params += " ";
		params += "*";
	}
	if (chan.getIsLimit())
	{
		if (!params.empty())
			params += " ";
		oss << chan.getLimit();
		params += oss.str();
	}
}

} /* namespace irc */
