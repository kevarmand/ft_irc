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
	std::cout << std::endl << "---------" << std::endl;
	std::cout << _listenSocket << std::endl;
	int clientSocket = ::accept(_listenSocket, (sockaddr*)&clientAddress, &addrLen);
	std::cout << "---------" << std::endl;
	if (clientSocket < 0) {
		if (errno == EINTR || errno == EAGAIN || errno == EWOULDBLOCK)
			return;
		if (errno == EMFILE || errno == ENFILE) {
			//log::sockClose(_listenSocket, "accept() failed: too many open files");
			//fermer notre _fdIdle pour accepter la connexion et la fermer directement
			std::cout << _fdIdle;
			::close(_fdIdle);
			_fdIdle = -1;
			std::cout << "Warning: too many open files, dropping connection" << std::endl;
			
			clientSocket = ::accept(_listenSocket, (sockaddr*)&clientAddress, &addrLen);
			std::cout << "Connection accepted and dropped using fd: " << clientSocket << std::endl;
			if (clientSocket >= 0) {
				::close(clientSocket);
			}
			//rouvrir un fd bloqué pour ne pas saturer le serveur
			_fdIdle = ::socket(AF_INET, SOCK_STREAM, 0);
			std::cout << "le fdIdle recréé est : " << _fdIdle << std::endl;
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
}
