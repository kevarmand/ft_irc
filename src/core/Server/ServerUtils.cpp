#include "Server.hpp"

/*
** =========================
**  Channel utils
** =========================
*/

//cree un chan, detruiteur le chan
Channel&	Server::createChannel(const std::string &name)
{
	_channels.push_back(Channel(name));
	return _channels.back();
}

void	Server::removeChannel(Channel *chan)
{
	std::vector<Channel>::iterator it = _channels.begin();

	while (it != _channels.end()) {
		if (&(*it) == chan) {
			_channels.erase(it);
			return;
		}
		++it;
	}
}

Client* Server::findClientById(int64_t id) {
	size_t i = 0;

	while (i < _clients.size()) {
		if (_clients[i].getClientId() == id)
			return &_clients[i];
		++i;
	}
	return NULL;
}

const Client* Server::findClientById(int64_t id) const {
	size_t i = 0;

	while (i < _clients.size()) {
		if (_clients[i].getClientId() == id)
			return &_clients[i];
		++i;
	}
	return NULL;
}

Channel *Server::findChannelByName(const std::string &name) {
	size_t i = 0;
	while (i < _channels.size()) {
		if (_channels[i].getName() == name)
			return &_channels[i];
		++i;
	}
	return 0;
}

Channel const *Server::findChannelByName(const std::string &name) const {
	size_t i = 0;
	while (i < _channels.size()) {
		if (_channels[i].getName() == name)
			return &_channels[i];
		++i;
	}
	return 0;
}

/***
 * 
 * Find a client by their nickname.
 * @param nick The nickname of the client to find.
 * @return A pointer to the Client object if found, otherwise nullptr.
 * 
 */
Client *Server::findClientByNickname(const std::string &nick) {
	size_t i = 0;
	while (i < _clients.size()) {
		if (_clients[i].getNickname() == nick)
			return &_clients[i];
		++i;
	}
	return 0;
}

Client const *Server::findClientByNickname(const std::string &nick) const {
	size_t i = 0;
	while (i < _clients.size()) {
		if (_clients[i].getNickname() == nick)
			return &_clients[i];
		++i;
	}
	return 0;
}
