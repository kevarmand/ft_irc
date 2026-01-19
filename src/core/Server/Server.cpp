#include "Server.hpp"
#include <unistd.h>

Server::Server(int port, const std::string &password) :
	_port(port), 
	_password(password),
	_listenSocket(-1),
	_nextClientId(1)
{
	// 1) Création du socket
	_listenSocket = setSocket();

	// 2) Bind + listen
	setServer();
}

Server::~Server() {
	if (_listenSocket >= 0)
		close(_listenSocket);
}

void Server::run() {
	fd_set readFds;
	fd_set writeFds;

	while (true) {
		setSelect(readFds, writeFds);
		setNewClient(readFds);
		recvReadyClients(readFds);
		processClientsCommands();
		sendReadyClients(writeFds);
	}
}

void Server::addClient(int socket) {
	_clients.push_back(Client(socket, _nextClientId++));
}

void Server::removeClient(Client &client)
{
	const int		fd = client.getSocket();
	const int64_t	id = client.getClientId();

	for (std::vector<Channel>::iterator it = _channels.begin(); it != _channels.end();) {
		Channel &chan = *it;

		chan.removeOperatorId(id);
		chan.removeGuestId(id);
		chan.removeMemberId(id);

		if (chan.isEmpty())
			it = _channels.erase(it);
		else
			++it;
	}
	for (std::vector<Client>::iterator it = _clients.begin(); it != _clients.end(); ++it) {
		if (&(*it) == &client) {
			if (fd >= 0)
				::close(fd);
			_clients.erase(it);
			break;
		}
	}
}
