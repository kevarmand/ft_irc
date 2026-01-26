#include "Server.hpp"
#include "log.hpp"
#include <cerrno>
#include <sys/socket.h>

void Server::recvReadyClients(fd_set & readFds) {
	log::bannerRecvBegin();
	for (size_t i = 0; i < _clients.size(); ++i) {
		Client &client = _clients[i];
		if (client.isBot())
			continue;
		if (client.isToDelete())
			continue;
		if (FD_ISSET(client.getSocket(), &readFds)) {
			char buffer[4096];
			ssize_t bytesRead = recv(client.getSocket(), buffer, sizeof(buffer), 0);
			if (bytesRead > 0) {
				log::recvChunk(client, buffer, (size_t)bytesRead);
				client.appendIn(buffer, (size_t)bytesRead);
			}
			else if (bytesRead == 0) {
				dropClient(client, "Client disconnected");
			}
			else {
				if (errno == EINTR || errno == EAGAIN || errno == EWOULDBLOCK)
					continue;
				dropClient(client, "Recv error");
			}
		}
	}
	log::bannerRecvEnd();
}
