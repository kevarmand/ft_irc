#include "ircReplies.hpp"
#include "Client.hpp"
#include "Channel.hpp"
#include "log.hpp"
#include "Server.hpp"
#include "dispatcher.hpp"
#include <vector>

static std::string partReasonOrEmpty(const std::vector<std::string>& args)
{
	if (args.size() < 3)
		return "";
	return args[2];
}

/***
 * Retour possible :
 *	ERR_NEEDMOREPARAMS		 	461
 *	ERR_NOSUCHCHANNEL			403
 *	ERR_NOTONCHANNEL			442
 */
e_cmd_status	Server::handlePart(Client &client, const std::vector<std::string> &args) {
	// 461
	if (args.size() < 2) {
		irc::errNeedMoreParams(client, "PART");
		return CMD_OK;
	}

	Channel *chan = findChannelByName(args[1]);
	// 403
	if (!chan) {
		irc::errNoSuchChannel(client, args[1]);
		return CMD_OK;
	}

	// 442
	if (!chan->isMember(client)) {
		irc::errNotOnChannel(client, chan->getName());
		return CMD_OK;
	}

	const std::string reason = partReasonOrEmpty(args);
	broadcastPart(*chan, client, reason);
	log::parted(client, chan->getName(), reason);
	chan->removeMember(client);
	if (chan->isRemovable())
		removeChannel(chan);

	return CMD_OK;
}
