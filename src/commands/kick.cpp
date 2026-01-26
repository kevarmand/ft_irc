#include "dispatcher.hpp"
#include "ircReplies.hpp"
#include "Client.hpp"
#include "Channel.hpp"
#include "Server.hpp"
#include "protocolHelper.hpp"
#include "log.hpp"


/* retour possible :
 *	ERR_NEEDMOREPARAMS			461
 *	ERR_NOTONCHANNEL			442
 *	ERR_CHANOPRIVSNEEDED		482
 *	ERR_USERNOTINCHANNEL		441
 *	ERR_BADCHANMASK				476
 */
e_cmd_status	Server::handleKick(Client &client, const std::vector<std::string> &args) {
	// 461
	if (args.size() < 3) {
		irc::errNeedMoreParams(client, "KICK");
		return CMD_OK;
	}

	if (!isValidChannelName(args[1])) {
		irc::errBadChanMask(client, args[1]);
		return CMD_OK;
	}
	
	// find chan
	Channel *chan = findChannelByName(args[1]);
	if (!chan) {
		irc::errNoSuchChannel(client, args[1]);
		return CMD_OK;
	}

	// 442
	if (!chan->isMember(client)) {
		irc::errNotOnChannel(client, chan->getName());
		return CMD_OK;
	}

	// 482
	if (!chan->isOperator(client)) {
		irc::errChanOpPrivsNeeded(client, chan->getName());
		return CMD_OK;
	}

	// 441
	Client *target = findClientByNickname(args[2]);
	if (!target || !chan->isMember(*target)) {
		irc::errUserNotInChannel(client, args[2], chan->getName());
		return CMD_OK;
	}
	const std::string reason = (args.size() >= 4) ? args[3] : "";
	broadcastKick(*chan, client, args[2], reason);
	log::kicked(client, args[2], chan->getName(), reason);
	chan->removeMember(*target);
	if (chan->isRemovable())
		this->removeChannel(chan);

	return CMD_OK;
}
