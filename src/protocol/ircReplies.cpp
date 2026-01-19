/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ircReplies.cpp                                      :+:      :+:    :+:   */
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
#include "ircBuild.hpp"

namespace irc
{

static std::string g_serverName = "OhYeahServer";

void setServerName(const std::string& name)
{
	if (!name.empty())
		g_serverName = name;
}

const std::string& serverName(void)
{
	return g_serverName;
}

/* Builders defined in ircBuild.cpp (not in public header) */

/* ===================== ERR_* wrappers ===================== */

bool errWrongPassword(Client& c)
{
	return deliverLine(c, buildNumericFixed(c, ERR_PASSWDMISMATCH, "", "", ""));
}

bool errNotRegistered(Client& c)
{
	return deliverLine(c, buildNumericFixed(c, ERR_NOTREGISTERED, "", "", ""));
}

bool errNeedMoreParams(Client& c, const std::string& cmd)
{
	return deliverLine(c, buildNumericFixed(c, ERR_NEEDMOREPARAMS, cmd, "", ""));
}

bool errAlreadyRegistered(Client& c)
{
	return deliverLine(c, buildNumericFixed(c, ERR_ALREADYREGISTRED, "", "", ""));
}

bool errErroneousNick(Client& c, const std::string& nickname)
{
	return deliverLine(c, buildNumericFixed(c, ERR_ERRONEUSNICKNAME, nickname, "", ""));
}

bool errNickInUse(Client& c, const std::string& nickname)
{
	return deliverLine(c, buildNumericFixed(c, ERR_NICKNAMEINUSE, nickname, "", ""));
}

bool errNoSuchChannel(Client& c, const std::string& channel)
{
	return deliverLine(c, buildNumericFixed(c, ERR_NOSUCHCHANNEL, channel, "", ""));
}

bool errBadChannelKey(Client& c, const std::string& channel)
{
	return deliverLine(c, buildNumericFixed(c, ERR_BADCHANNELKEY, channel, "", ""));
}

bool errInviteOnly(Client& c, const std::string& channel)
{
	return deliverLine(c, buildNumericFixed(c, ERR_INVITEONLYCHAN, channel, "", ""));
}

bool errChannelIsFull(Client& c, const std::string& channel)
{
	return deliverLine(c, buildNumericFixed(c, ERR_CHANNELISFULL, channel, "", ""));
}

bool errNoSuchNick(Client& c, const std::string& nick)
{
	return deliverLine(c, buildNumericFixed(c, ERR_NOSUCHNICK, nick, "", ""));
}

bool errCannotSendToChan(Client& c, const std::string& channel)
{
	return deliverLine(c, buildNumericFixed(c, ERR_CANNOTSENDTOCHAN, channel, "", ""));
}

bool errNoTextToSend(Client& c)
{
	return deliverLine(c, buildNumericFixed(c, ERR_NOTEXTTOSEND, "", "", ""));
}

bool errNotOnChannel(Client& c, const std::string& channel)
{
	return deliverLine(c, buildNumericFixed(c, ERR_NOTONCHANNEL, channel, "", ""));
}

bool errChanOpPrivsNeeded(Client& c, const std::string& channel)
{
	return deliverLine(c, buildNumericFixed(c, ERR_CHANOPRIVSNEEDED, channel, "", ""));
}

bool errUserNotInChannel(Client& c, const std::string& nick, const std::string& channel)
{
	return deliverLine(c, buildNumericFixed(c, ERR_USERNOTINCHANNEL, nick, channel, ""));
}

bool errUserOnChannel(Client& c, const std::string& nick, const std::string& channel)
{
	return deliverLine(c, buildNumericFixed(c, ERR_USERONCHANNEL, nick, channel, ""));
}

bool errUnknownCommand(Client& c, const std::string& cmd)
{
	return deliverLine(c, buildNumericFixed(c, ERR_UNKNOWNCOMMAND, cmd, "", ""));
}

bool errUnknownModeChar(Client& c, const std::string& modeChar)
{
	return deliverLine(c, buildNumericFixed(c, ERR_UNKNOWNMODE, modeChar, "", ""));
}

bool errNoRecipient(Client& c)
{
	return deliverLine(c, buildNumericFixed(c, ERR_NORECIPIENT, "", "", ""));
}

bool errBadChanMask(Client& c, const std::string& channel)
{
	return deliverLine(c, buildNumericFixed(c, ERR_BADCHANMASK, channel, "", ""));
}

bool errNonicknameGiven(Client& c)
{
	return deliverLine(c, buildNumericFixed(c, ERR_NONICKNAMEGIVEN, "", "", ""));
}

/* ===== src/protocol/ircReplies.cpp ===== */

bool errNoSuchServer(Client& c, const std::string& server)
{
	return deliverLine(c, buildNumericFixed(c, ERR_NOSUCHSERVER, server, "", ""));
}

bool errNoOrigin(Client& c)
{
	return deliverLine(c, buildNumericFixed(c, ERR_NOORIGIN, "", "", ""));
}




/* ===================== RPL_* wrappers ===================== */

bool rplWelcome(Client& c)
{
	return deliverLine(c, buildNumericFixed(c, RPL_WELCOME, "", "", ""));
}

bool rplNoTopic(Client& c, const std::string& channel)
{
	return deliverLine(c, buildNumericFixed(c, RPL_NOTOPIC, channel, "", ""));
}

bool rplTopic(Client& c, const std::string& channel, const std::string& topic)
{
	return deliverLine(c, buildNumericTrailing(c, RPL_TOPIC, channel, "", "", topic));
}

bool rplInviting(Client& c, const std::string& nick, const std::string& channel)
{
	return deliverLine(c, buildNumericFixed(c, RPL_INVITING, nick, channel, ""));
}

bool rplNamReply(Client& c, const std::string& symbol, const std::string& channel, const std::string& names)
{
	return deliverLine(c, buildNumericTrailing(c, RPL_NAMREPLY, symbol, channel, "", names));
}

bool rplEndOfNames(Client& c, const std::string& channel)
{
	return deliverLine(c, buildNumericFixed(c, RPL_ENDOFNAMES, channel, "", ""));
}

/* ===================== MSG (single target) ===================== */

void msgPrivmsgToUser(Client& from, Client& to, const std::string& text)
{
	deliverLine(to, buildPrivmsgToUser(from, to, text));
}

void msgInviteUser(Client& from, Client& to, const std::string& channel)
{
	deliverLine(to, buildInviteUser(from, to, channel));
}

void msgPong(Client& to, const std::string& token)
{
	deliverLine(to, buildPongMsg(token));
}

void msgCapLs(Client& client, const std::string& caps)
{
	deliverLine(client, buildCap(client, "LS", caps));
}

void	msgCapNak(Client& client, const std::string& reqCaps)
{
	deliverLine(client, buildCap(client, "NAK", reqCaps));
}

bool rplChannelModeIs(Client& c, const Channel& chan)
{
	std::string modes;
	std::string params;

	buildChannelModeIs(chan, modes, params);
	return deliverLine(c, buildNumericFixed(c, RPL_CHANNELMODEIS, chan.getName(), modes, params));
}

} /* namespace irc */
