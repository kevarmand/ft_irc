#include "dispatcher.hpp"
#include "ircReplies.hpp"
#include "Server.hpp"
#include "Client.hpp"
#include "log.hpp"
#include "protocolHelper.hpp"

bool Server::nickAlreadyInUse(const std::string &nickname, const Client *except) const {
	size_t i = 0;
	while (i < _clients.size()) {
		const Client &c = _clients[i];
		if ((!except || &c != except) && c.getNickname() == nickname)
			return true;
		++i;
	}
	return false;
}

/***
 * Retours possibles :
 *	ERR_NONICKNAMEGIVEN				431
 * 	ERR_ERRONEOUSNICK				432
 * 	ERR_NICKINUSE					433
 *	ERR_NICKCOLLISION				436 //non traiter
 * 	RPL_WELCOME						001
 */
e_cmd_status	Server::handleNick(Client &client, const std::vector<std::string> &args) {
	// 431 si pas de nick
	if (args.size() < 2) {
		irc::errNonicknameGiven(client);
		return CMD_OK;
	}

	const std::string nickname = args[1];
	// 432 si nick invalide
	if (!isValidNick(nickname)) {
		irc::errErroneousNick(client, nickname);
		return CMD_OK;
	}

	// 433 si nick déjà pris
	if (nickAlreadyInUse(nickname, &client)) {
		irc::errNickInUse(client, nickname);
		return CMD_OK;
	}

	// OK
	const std::string oldNick = client.getNickname();
	client.setNickname(nickname);
	log::nickChanged(client, oldNick, nickname);

	// tentative register si tout est prêt
	if (client.tryRegisterIfReady()) {
		log::stateRegistered(client);
		irc::rplWelcome(client);
	}

	return CMD_OK;
}
