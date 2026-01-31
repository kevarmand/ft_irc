#include 	"Server.hpp"

#include <sys/socket.h>
#include <cerrno>
#include "log.hpp"
#include <sys/types.h>
#include <unistd.h>
#include <fcntl.h>
#include <arpa/inet.h>
#include <sstream> // ostringstream
#include <stdexcept>
#include <iostream>

bool	stopRequested();
#define MAX_PENDING_CONNECTIONS 42

void Server::setNewClient(fd_set &readFds)
{
	if (!FD_ISSET(_listenSocket, &readFds))
		return;

	for (int i = 0; i < MAX_PENDING_CONNECTIONS; ++i) {
		sockaddr_in clientAddress;
		socklen_t addrLen = sizeof(clientAddress);
		int clientSocket = ::accept(_listenSocket, (sockaddr *)&clientAddress, &addrLen);

		if (clientSocket < 0) {
			if (errno == EINTR) {
				if (stopRequested())
					return;
				continue;
			}
			if (errno == EAGAIN || errno == EWOULDBLOCK)
				return;
			if (errno == EMFILE || errno == ENFILE) {
				//peut etre log d une facon ou d une autre le idle trick : interessant niveau evaluation 
				if (_fdIdle >= 0) {//legalite serAIdans un cas extrmeent bizard on a fermer stdin puis reouvert....
					log::sockClose(_fdIdle, "free idle fd (fd limit reached)");
					::close(_fdIdle);
					_fdIdle = -1;
				}
				clientSocket = ::accept(_listenSocket, (sockaddr *)&clientAddress, &addrLen);
				if (clientSocket >= 0)
				{
					::close(clientSocket);
					log::sockClose(clientSocket, "drain pending connection (fd limit reached)");
				}
				_fdIdle = ::socket(AF_INET, SOCK_STREAM, 0);
				log::sockClose(_fdIdle, "drain attempt failed (fd limit reached)");
				if (_fdIdle < 0) {
					_fdIdle = -1;
					return;
				}
				if (_fdIdle >= FD_SETSIZE) {
					::close(_fdIdle);
					_fdIdle = -1;
					return;
				}
				return;
			}
			log::sockClose(_listenSocket, "accept() failed");
			return;
		}
		if (clientSocket >= FD_SETSIZE) {
			::close(clientSocket);
			log::sockClose(clientSocket, "client socket fd too large");
			continue;
		}
		if (setNonBlocking(clientSocket) < 0) {
			::close(clientSocket);
			continue;
		}
		addClient(clientSocket);
		log::clientAccepted(_clients.back());
	}
}
