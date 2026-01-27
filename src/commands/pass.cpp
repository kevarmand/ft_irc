#include "dispatcher.hpp"
#include "ircReplies.hpp"
#include "Client.hpp"
#include "Server.hpp"
#include "log.hpp"

/***
 * Retours possibles :
 *	ERR_NEEDMOREPARAMS			461
 *	ERR_ALREADYREGISTRED		462
 *	ERR_WRONGPASSWORD			464
 */
e_cmd_status	Server::handlePass(Client &client, const std::vector<std::string> &args) {
	// 461 si pas assez params
	if (args.size() < 2) {
		irc::errNeedMoreParams(client, "PASS");
		return CMD_OK;
	}

	// 462 si déjà authenticated
	if (client.getAuthenticatedStatus()) {
		irc::errAlreadyRegistered(client);
		return CMD_OK;
	}

	// mauvais password -> message + drop client
	if (args[1] != _password) {
		irc::errWrongPassword(client);
		dropClient(client, "Wrong password");
		return CMD_DROP_CLIENT;
	}

	// OK -> authenticated + tentative register si tout est prêt
	client.setAuthenticated();
	if (client.tryRegisterIfReady()) {
		irc::rplWelcome(client);
		log::stateRegistered(client);
	}
	return CMD_OK;
}
