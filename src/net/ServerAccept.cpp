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

void Server::setNewClient(fd_set &readFds) {
	if (!FD_ISSET(_listenSocket, &readFds))
		return;

	sockaddr_in clientAddress;
	socklen_t addrLen = sizeof(clientAddress);
	int clientSocket = ::accept(_listenSocket, (sockaddr*)&clientAddress, &addrLen);
	if (clientSocket < 0) {
		if (errno == EINTR || errno == EAGAIN || errno == EWOULDBLOCK)
			return;
		if (errno == EMFILE || errno == ENFILE) {
			//log::sockClose(_listenSocket, "accept() failed: too many open files");
			//fermer notre _fdIdle pour accepter la connexion et la fermer directement
			::close(_fdIdle);
			_fdIdle = -1;			
			clientSocket = ::accept(_listenSocket, (sockaddr*)&clientAddress, &addrLen);
			if (clientSocket >= 0) {
				::close(clientSocket);
			}
			//rouvrir un fd bloqué pour ne pas saturer le serveur
			_fdIdle = ::socket(AF_INET, SOCK_STREAM, 0);
			if (_fdIdle < 0)
				throw std::runtime_error("failed to recreate idle fd socket");
			return;
		}
		log::sockClose(_listenSocket, "accept() failed");
		return;
	}
	if (setNonBlocking(clientSocket) < 0) {
		::close(clientSocket);
		return;
	}
	addClient(clientSocket);
	log::clientAccepted(_clients.back());
}
