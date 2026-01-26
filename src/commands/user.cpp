#include "dispatcher.hpp"
#include "ircReplies.hpp"
#include "Client.hpp"
#include "Server.hpp"
#include "log.hpp"

/***
 * Retour possible :
 * 	ERR_NEEDMOREPARAMS			461
 * 	ERR_ALREADYREGISTRED		462
 */
e_cmd_status	Server::handleUser(Client &client, const std::vector<std::string> &args) {
	// 461
	if (args.size() < 5) {
		irc::errNeedMoreParams(client, "USER");
		return CMD_OK;
	}

	// 462
	if (client.getRegisteredStatus()) {
		irc::errAlreadyRegistered(client);
		return CMD_OK;
	}

	// OK
	client.setUsername(args[1]);
	if (client.tryRegisterIfReady()) {
		log::stateRegistered(client);
		irc::rplWelcome(client);
	}
	return CMD_OK;
}
//Petit completment pour USER on va ignorer les parametres hostname, servername et realname
//Inutile pour notre projet mais existant dans la norme IRC
//Donc on choisi de verifier qu il existe bien 4 parametres au total
//mais n utiliser que le 2eme (username)