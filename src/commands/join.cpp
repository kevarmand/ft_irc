#include "dispatcher.hpp"
#include "Client.hpp"
#include "Channel.hpp"
#include "Server.hpp"
#include "ircReplies.hpp"
#include "protocolHelper.hpp"
#include "log.hpp"

#include <string>
#include <vector>

static void	sendTopicAndNames(Server& server, Client& client, Channel& chan) {
	// TOPIC (331/332)
	if (chan.getTopic().empty())
		irc::rplNoTopic(client, chan.getName());
	else
		irc::rplTopic(client, chan.getName(), chan.getTopic());

	// NAMES (353) + 366
	// symbol "*" si invite-only, sinon "="
	const std::string symbol = chan.getInviteOnly() ? "*" : "=";

	std::string names;

	const std::vector<int64_t>& ids = chan.getMemberIds();

	for (size_t i = 0; i < ids.size(); ++i) {
		const Client* user = server.findClientById(ids[i]);
		if (!names.empty())
			names += " ";
		if (chan.isOperatorId(ids[i]))
			names += "@";
		names += user->getNickname();
	}

	// trailing = "nick1 nick2 ..."
	irc::rplNamReply(client, symbol, chan.getName(), names);
	irc::rplEndOfNames(client, chan.getName());
}


static bool canJoinExisting(Channel* chan,
						Client& client,
						const std::vector<std::string>& args)
{
	// déjà dedans => stop silencieux (comme ton code via stopCommand/break)
	if (chan->isMember(client))
		return false;

	// +l err 471
	if (chan->isFull())
	{
		irc::errChannelIsFull(client, chan->getName());
		return false;
	}

	// +k err475
	if (chan->getPasswordRequired())
	{
		if (args.size() < 3 || !chan->comparePassword(args[2]))
		{
			irc::errBadChannelKey(client, chan->getName());
			return false;
		}
	}

	// +i err 473
	if (chan->getInviteOnly())
	{
		if (chan->isGuest(client))
			chan->removeGuest(client);
		else
		{
			irc::errInviteOnly(client, chan->getName());
			return false;
		}
	}

	return true;
}

static void	finalizeNewChannel(Channel &chan, Client &client, const std::vector<std::string> &args) {
	if (args.size() > 2) {
		chan.setPasswordRequired();
		chan.setPassword(args[2]);
	}
	chan.addMember(client);
	chan.giveOperatorStatus(client);
}

/***
 * Retours possibles :
 *
 *      ERR_NEEDMOREPARAMS          461
 *      ERR_BANNEDFROMCHAN          474 //non traite ici
 *      ERR_INVITEONLYCHAN          473
 *      ERR_BADCHANNELKEY           475
 *      ERR_CHANNELISFULL           471
 *      ERR_BADCHANMASK             476
 *      ERR_NOSUCHCHANNEL           403 //non traite ici
 *      ERR_TOOMANYCHANNELS         405 //non traite ici
 *
 *      RPL_TOPIC                   332
 *      RPL_NOTOPIC                 331
 *      RPL_NAMREPLY                353
 *      RPL_ENDOFNAMES              366
 */
e_cmd_status	Server::handleJoin(Client &client, const std::vector<std::string> &args) {

	// 461
	if (args.size() < 2) {
		irc::errNeedMoreParams(client, "JOIN");
		return CMD_OK;
	}

	// 476
	if (!isValidChannelName(args[1])) {
		irc::errBadChanMask(client, args[1]);
		return CMD_OK;
	}

	Channel *chan = findChannelByName(args[1]);
	if (!chan) {
		if (args.size() > 2 && !isValidChannelPassword(args[2])) {
			irc::errBadChannelKey(client, args[1]);
			return CMD_OK;
		}

		Channel &created = createChannel(args[1]);

		finalizeNewChannel(created, client, args);
		broadcastJoin(created, client);
		log::joined(client, created.getName());
		sendTopicAndNames(*this, client, created);
		return CMD_OK;
	}

	if (!canJoinExisting(chan, client, args))
		return CMD_OK;

	chan->addMember(client);
	broadcastJoin(*chan, client);
	log::joined(client, chan->getName());
	sendTopicAndNames(*this, client, *chan);
	return CMD_OK;
}