#include 	"Server.hpp"

#include <sys/socket.h>
#include <sys/types.h>
#include <unistd.h>
#include <fcntl.h>
#include <arpa/inet.h>
#include <sstream> // ostringstream

void Server::setNewClient(fd_set &readFds) {
	if (!FD_ISSET(_listenSocket, &readFds))
		return;

	sockaddr_in clientAddress;
	socklen_t addrLen = sizeof(clientAddress);
	int clientSocket = ::accept(_listenSocket, (sockaddr*)&clientAddress, &addrLen);
	if (clientSocket < 0)
		return;

	if (setNonBlocking(clientSocket) < 0) {
		::close(clientSocket);
		return;
	}
	addClient(clientSocket);
}
