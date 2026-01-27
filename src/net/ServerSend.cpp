#include "Server.hpp"
#include "log.hpp"
#include <sys/socket.h>
#include <sstream>
#include <iomanip>
#include <cctype>
#include <cerrno>
#include <iostream>


void Server::sendReadyClients(fd_set &writeFds) {
	log::bannerSendBegin();
	for (size_t i = 0; i < _clients.size(); ++i) {
		Client &client = _clients[i];
		if (client.isBot())
			continue;
		if (client.isToDelete())
			continue;
		const int fd = client.getSocket();

		if (!client.hasPendingOutput())
			continue;
		if (!FD_ISSET(fd, &writeFds))
			continue;
		const std::string chunk = client.peekOut(512); // ou 1024, comme tu veux
		if (chunk.empty())
			continue;
		const ssize_t sent = ::send(fd, chunk.c_str(), chunk.size(), 0);
		if (sent > 0) {
			log::sendChunk(client, chunk.c_str(), (size_t)sent);
			client.consumeOut((size_t)sent);
		}
		else if (sent == 0) {
			dropClient(client, "Connection closed");
		}
		else {
			if (errno == EINTR || errno == EAGAIN || errno == EWOULDBLOCK)
				continue;
			dropClient(client, "Send error");
		}
	}
	log::bannerSendEnd();
}
