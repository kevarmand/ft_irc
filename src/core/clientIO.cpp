#include "clientIO.hpp"
#include <cstring>
#include "dispatcher.hpp"
#include <errno.h>
#include <sys/socket.h>
#include "Server.hpp"
#include "protocolHelper.hpp"
#include "log.hpp"

bool deliverLine(Client &user, const std::string &msg) {
	log::out(user, msg);
	user.queueOutLine(msg); // ajoute msg + "\r\n"
	return true;
	// TODO gérer les la taille max de buffer
}

bool Server::processClientLines(Client &client)  {
	while (client.hasLine()) {
		const std::string line = client.popLine(); // déjà sans \r\n
		if (line.empty())
			continue;
		log::in(client, line);
		std::vector<std::string> args = parseCommand(line);
		if (args.empty())
			continue;

		const e_cmd_status st = this->dispatchOneCommand(client, args);
		if (st == CMD_DROP_CLIENT)
			return false; // le caller supprime le client
	}
	return true;
}

void Server::processClientsCommands() {
	size_t i = 0;
	while (i < _clients.size()) {
		Client &client = _clients[i];
		if (!this->processClientLines(client)) {
			this->removeClient(client);
			// Ne pas i++ : removeClient a modifié _clients (swap/pop ou erase)
			continue;
		}
		++i;
	}
}
