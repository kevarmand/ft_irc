#include "dispatcher.hpp"
#include "Client.hpp"
#include "Channel.hpp"
#include "Server.hpp"
#include "ircReplies.hpp"

#include <string>
#include <vector>

/***
 * Retour possible :
 *	ERR_NORECIPIENT				411
 *	ERR_NOTEXTTOSEND			412
 *	ERR_NOSUCHNICK				401
 *	ERR_NOSUCHCHANNEL			403
 *	ERR_CANNOTSENDTOCHAN		404
 *	ERR_NOTOPLEVEL				413 //non traiter
 *	ERR_TOOMANYTARGETS			407 //non traiter
 *	ERR_WILDTOPLEVEL			414 //non traiter
 *	RPL_AWAY					301 //non traiter
 */
e_cmd_status	Server::handlePrivmsg(Client &client, const std::vector<std::string> &args) {
	// 411 ERR_NORECIPIENT
	if (args.size() < 2) {
		irc::errNoRecipient(client);
		return CMD_OK;
	}

	const std::string& target = args[1];
	// 412 ERR_NOTEXTTOSEND
	if (args.size() < 3 || args[2].empty()) {
		irc::errNoTextToSend(client);
		return CMD_OK;
	}

	const std::string& msg = args[2];
	const bool isChannel = (!target.empty() && (target[0] == '#' || target[0] == '&'));

	// CHANNEL
	if (isChannel) {
		Channel *chan = findChannelByName(target);
		if (!chan) {
			irc::errNoSuchChannel(client, target); // 403 <channel>
			return CMD_OK;
		}

		if (!chan->isMember(client)) {
			irc::errCannotSendToChan(client, chan->getName()); // 404 <channel>
			return CMD_OK;
		}
		sendPrivmsgChannel(*chan, client, msg);
		return CMD_OK;
	}

	// USER
	Client *targetClient = findClientByNickname(target);
	if (!targetClient) {
		irc::errNoSuchNick(client, target); // 401 <nick>
		return CMD_OK;
	}
	irc::msgPrivmsgToUser(client, *targetClient, msg);

	return CMD_OK;
}
