#include "dispatcher.hpp"
#include "ircReplies.hpp"
#include "Client.hpp"
#include "Server.hpp"
#include "log.hpp"
#include "protocolHelper.hpp"

/***
 * Retour possible :
 *	ERR_NEEDMOREPARAMS			461
 *	ERR_NOSUCHCHANNEL			403
 *	ERR_BADCHANMASK				476
 *	ERR_NOTONCHANNEL			442
 *	ERR_CHANOPRIVSNEEDED		482
 *	RPL_TOPIC					332
 *	RPL_NOTOPIC					331
 */
e_cmd_status	Server::handleTopic(Client &client, const std::vector<std::string> &args) {

	// 461 ERR_NEEDMOREPARAMS
	if (args.size() < 2) {
		irc::errNeedMoreParams(client, "TOPIC");
		return CMD_OK;
	}

	const std::string& chanName = args[1];

	// Recherche du channel
	if (!isValidChannelName(chanName)) {
		irc::errBadChanMask(client, chanName); // 476
		return CMD_OK;
	}

	Channel *chan = findChannelByName(chanName);
	if (!chan) {
		irc::errNoSuchChannel(client, chanName); // 403
		return CMD_OK;
	}

	// 442 ERR_NOTONCHANNEL
	if (!chan->isMember(client)) {
		irc::errNotOnChannel(client, chan->getName());
		return CMD_OK;
	}

	/*
	** Lecture du topic (pas de nouveau topic fourni)
	** TOPIC #chan
	*/
	if (args.size() < 3) {
		if (chan->getTopic().empty())
			irc::rplNoTopic(client, chan->getName());   // 331
		else
			irc::rplTopic(client, chan->getName(), chan->getTopic()); // 332
		return CMD_OK;
	}

	/*
	** Modification du topic
	*/
	// +t : seuls les opérateurs peuvent changer le topic
	if (chan->getTopicRestriction() &&
		!chan->isOperator(client)) {
		irc::errChanOpPrivsNeeded(client, chan->getName()); // 482
		return CMD_OK;
	}

	// Changement du topic
	const std::string& newTopic = args[2];
	chan->setTopic(newTopic);
	if (newTopic.empty())
		log::topicCleared(client, chan->getName());
	else
		log::topicSet(client, chan->getName(), newTopic);
	broadcastTopic(*chan, client, newTopic);
	return CMD_OK;
}
