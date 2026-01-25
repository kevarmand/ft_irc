#include 	"Server.hpp"

#include <sys/socket.h>
#include <cerrno>
#include "log.hpp"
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
	if (clientSocket < 0) {
		if (errno == EINTR || errno == EAGAIN || errno == EWOULDBLOCK)
			return;
		if (errno == EMFILE || errno == ENFILE) {
			log::sockClose(_listenSocket, "accept() failed: too many open files");
			//fermer notre _fdIdle pour accepter la connexion et la fermer directement
			::close(_fdIdle);
			_fdIdle = -1;
			clientSocket = ::accept(_listenSocket, (sockaddr*)&clientAddress, &addrLen);
			if (clientSocket >= 0) {
				::close(clientSocket);
			}
			//rouvrir un fd bloqué sur /dev/null
			_fdIdle = ::open("/dev/null", O_RDONLY);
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
