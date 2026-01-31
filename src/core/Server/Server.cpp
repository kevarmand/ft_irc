#include "Server.hpp"
#include "log.hpp"
#include <unistd.h>
#include <sys/socket.h>

bool	stopRequested();

Server::Server(int port, const std::string &password) :
	_port(port), 
	_password(password),
	_listenSocket(-1),
	_nextClientId(0)
{
	// 1) Création du socket
	_listenSocket = setSocket();

	// 2) Bind + listen
	setServer();

	// 3 )  Init bot
	initBot();
}
#include <iostream>
void Server::initBot() {
	_clients.push_back(Client(-1, _nextClientId++, true));
	Client& botClient = _clients.back();

	botClient.setNickname("HarryBotter");
	botClient.setUsername("TheBotWhoLived");
	botClient.setAuthenticated();
	botClient.setRegistered();
	
	_bot.bind(*this, botClient.getClientId());
}

Server::~Server() {
	size_t i;

	if (_listenSocket >= 0) {
		::close(_listenSocket);
		_listenSocket = -1;
	}

	i = 0;
	while (i < _clients.size()) {
		Client &client = _clients[i];
		if (client.isBot()) {
			++i;
			continue;
		}
		const int fd = client.getSocket();
		if (fd >= 0)
			::close(fd);
		++i;
	}
	_clients.clear();
	_channels.clear();
	if (_fdIdle >= 0)
		::close(_fdIdle);
	log::sockClose(_listenSocket, "server shutdown");
}

void Server::run() {
	fd_set readFds;
	fd_set writeFds;

	//bloque un fd pour le cas accept
	_fdIdle = ::socket(AF_INET, SOCK_STREAM, 0);
	if (_fdIdle < 0 || _fdIdle >= FD_SETSIZE)
		throw std::runtime_error("failed to create idle fd socket");
	while (!stopRequested()) {
		if (_fdIdle == -1) {
			_fdIdle = ::socket(AF_INET, SOCK_STREAM, 0);
			if (_fdIdle >= FD_SETSIZE) {
				::close(_fdIdle);
				_fdIdle = -1;
			}
			if (_fdIdle < 0)
				_fdIdle = -1;
		}
		//sleep(1); //évite boucle trop rapide en cas de pble
		setSelect(readFds, writeFds);
		log::printServerStatus(this);
		if (!stopRequested())
			setNewClient(readFds);
		if (!stopRequested())
			recvReadyClients(readFds);
		if (!stopRequested())
			processClientsCommands();
		if (!stopRequested())
			_bot.tick();
		if (!stopRequested())
			sendReadyClients(writeFds);
		if (!stopRequested())
			purgeDeletedClients();
	}
	// Message send a tout le monde 

}

void Server::addClient(int socket) {
	_clients.push_back(Client(socket, _nextClientId++));
}

void Server::removeClient(Client &client) {
	//TODO if(client.isBot()) handle bot removal differently
	const int		fd = client.getSocket();
	const int64_t	id = client.getClientId();

	for (std::vector<Channel>::iterator it = _channels.begin(); it != _channels.end();) {
		Channel &chan = *it;

		chan.removeOperatorId(id);
		chan.removeGuestId(id);
		chan.removeMemberId(id);

		if (chan.isRemovable())
			it = _channels.erase(it);
		else
			++it;
	}
	for (std::vector<Client>::iterator it = _clients.begin(); it != _clients.end(); ++it) {
		if (&(*it) == &client) {
			if (fd >= 0){
				::close(fd);
			}
			log::sockClose(fd, "client disconnected");
			_clients.erase(it);
			break;
		}
	}

}
