#include "dispatcher.hpp"
#include "Client.hpp"
#include "Channel.hpp"
#include "Server.hpp"
#include "ircReplies.hpp"
#include "protocolHelper.hpp"

#include <string>
#include <vector>

static bool isValidModeToken(const std::string& m) {
	if (m.size() != 2)
		return false;
	if (!(m[0] == '+' || m[0] == '-'))
		return false;
	if (!(m[1] == 'i' || m[1] == 't' || m[1] == 'k' || m[1] == 'o' || m[1] == 'l'))
		return false;
	return true;
}

e_cmd_status	Server::handleMode(Client &client, const std::vector<std::string> &args) {

	// 461
	if (args.size() < 2) {
		irc::errNeedMoreParams(client, "MODE");
		return CMD_OK;
	}

	const std::string& chanName = args[1];
	const std::string& mode = args[2];

	// 403
	Channel *chan = findChannelByName(args[1]);
	if (!chan) {
		irc::errNoSuchChannel(client, chanName);
		return CMD_OK;
	}

	// 442
	if (!chan->isMember(client)) {
		irc::errNotOnChannel(client, chan->getName());
		return CMD_OK;
	}

	if (args.size() < 3) {
		irc::rplChannelModeIs(client, *chan);
		return CMD_OK;
	}

	// 472
	if (!isValidModeToken(mode)) {
		std::string badChar = (mode.size() >= 2) ? std::string(1, mode[1]) : "?";
		irc::errUnknownModeChar(client, badChar);
		return CMD_OK;
	}

	// 482
	if (!chan->isOperator(client)) {
		irc::errChanOpPrivsNeeded(client, chan->getName());
		return CMD_OK;
	}

	// +i / -i
	if (mode == "+i") {
		chan->setInviteOnly();
		broadcastMode(*chan, client, mode, "");
		return CMD_OK;
	}
	if (mode == "-i") {
		chan->removeInviteOnly();
		broadcastMode(*chan, client, mode, "");
		return CMD_OK;
	}

	// +t / -t
	if (mode == "+t") {
		chan->setTopicRestriction();
		broadcastMode(*chan, client, mode, "");
		return CMD_OK;
	}
	if (mode == "-t") {	
		chan->removeTopicRestriction();
		broadcastMode(*chan, client, mode, "");
		return CMD_OK;
	}

	// +k / -k
	if (mode == "+k") {
		if (args.size() < 4) {
			irc::errNeedMoreParams(client, "MODE");
			return CMD_OK;
		}
		if (!isValidChannelPassword(args[3])) {
			irc::errBadChannelKey(client, chan->getName());
			return CMD_OK;
		}
		chan->setPasswordRequired();
		chan->setPassword(args[3]);
		broadcastMode(*chan, client, mode, args[3]);
		return CMD_OK;
	}
	if (mode == "-k") {
		chan->removePasswordRequired();
		broadcastMode(*chan, client, mode, "");
		return CMD_OK;
	}

	// +o / -o
	if (mode == "+o" || mode == "-o") {
		if (args.size() < 4) {
			irc::errNeedMoreParams(client, "MODE");
			return CMD_OK;
		}
		Client* target = findClientByNickname(args[3]);
		if (!target) {
			irc::errUserNotInChannel(client, args[3], chan->getName());
			return CMD_OK;
		}

		if (mode == "+o")
			chan->giveOperatorStatus(*target);
		else
			chan->removeOperatorStatus(*target);

		broadcastMode(*chan, client, mode, args[3]);
		return CMD_OK;
	}

	// +l / -l
	if (mode == "+l") {
		if (args.size() < 4) {
			irc::errNeedMoreParams(client, "MODE");
			return CMD_OK;
		}
		int limit = returnIntValue(args[3]);
		if (limit == -1) {
			irc::errNeedMoreParams(client, "MODE");
			return CMD_OK;
		}
		chan->setLimit(limit);
		broadcastMode(*chan, client, mode, args[3]);
		return CMD_OK;
	}
	if (mode == "-l") {
		chan->removeLimit();
		broadcastMode(*chan, client, mode, "");
		return CMD_OK;
	}

	return CMD_OK;
}
