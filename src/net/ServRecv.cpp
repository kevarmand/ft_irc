#include "Server.hpp"
#include <sys/socket.h>

void Server::recvReadyClients(fd_set & readFds) {
	for (size_t i = 0; i < _clients.size(); ++i) {
		Client &client = _clients[i];
		if (client.isBot())
			continue;
		if (FD_ISSET(client.getSocket(), &readFds)) {
			char buffer[4096];
			ssize_t bytesRead = recv(client.getSocket(), buffer, sizeof(buffer), 0);
			if (bytesRead > 0)
				client.appendIn(buffer, bytesRead);	
			else if (bytesRead == 0) {
				// Connection closed by client
				removeClient(client);
				--i; // Adjust index after removal
			}
			else {
				//TODO : Gerer les EAGAIN / EWOULDBLOCK /EINTR
				// Error occurred
				removeClient(client);
				--i; // Adjust index after removal
			}
		}
	}
}
