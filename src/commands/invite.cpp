#include "dispatcher.hpp"
#include "Client.hpp"
#include "Channel.hpp"
#include "Server.hpp"
#include "ircReplies.hpp"
#include <string>
#include <vector>
#include "log.hpp"

/***
 * Retour possible :
 *      ERR_NEEDMOREPARAMS		 	461
		ERR_NOSUCHNICK				401
		ERR_NOTONCHANNEL			442
		ERR_NOSUCHCHANNEL			403
		ERR_USERONCHANNEL			443
		ERR_CHANOPRIVSNEEDED		482
		RPL_INVITING            	341
		RPL_AWAY                //non traiter
 */
e_cmd_status	Server::handleInvite(Client &client,
						const std::vector<std::string> &args)
{
	// 461
	if (args.size() < 3) {
		irc::errNeedMoreParams(client, "INVITE");
		return CMD_OK;
	}

	const std::string& targetNick = args[1];
	const std::string& chanName = args[2];

	// 401 (no such nick)
	Client *target = findClientByNickname(targetNick);
	if (!target) {
		irc::errNoSuchNick(client, targetNick);
		return CMD_OK;
	}

	// 403 vrai question TODO CHEKCK ICI
	Channel *chan = findChannelByName(chanName);
	if (!chan) {
		irc::errNoSuchChannel(client, chanName);
		return CMD_OK;
	}

	// 442 : inviter depuis un chan où tu n'es pas membre -> interdit (ton code)
	if (!chan->isMember(client)) {
		irc::errNotOnChannel(client, chan->getName());
		return CMD_OK;
	}

	// 482 : si +i, seul un op peut inviter
	if (chan->getInviteOnly() && !chan->isOperator(client)) {
		irc::errChanOpPrivsNeeded(client, chan->getName());
		return CMD_OK;
	}

	// 443 : cible déjà dans le chan
	if (chan->isMember(*target)) {
		irc::errUserOnChannel(client, targetNick, chan->getName());
		return CMD_OK;
	}

	// OK : add guest + envoyer INVITE + RPL 341
	chan->addGuest(*target);
	irc::msgInviteUser(client, *target, chanName);
	irc::rplInviting(client, targetNick, chanName);
	log::invited(client, targetNick, chanName);
	return CMD_OK;
}

