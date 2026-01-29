#include "Server.hpp"

#include <sys/select.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <cerrno>
#include <stdexcept>
#include <signal.h>
#include <unistd.h>
#include <vector>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <cerrno>
#include <iostream>
#include "log.hpp"
// un serveur réseau gère plusieurs connexions en même temps grâce à select() (ou poll(), kqueue() ou epoll()). select() suffit pour un petit server local

void    Server::setSelect(fd_set & readFds, fd_set & writeFds) {
	FD_ZERO(&readFds); 												// on vide l'ensemble pour le reremplir à chaque boucle : select modifie le set. Donc on doit le reinitialiser à chaque fois
	FD_ZERO(&writeFds);
	if (_fdIdle != -1)
		FD_SET(_listenSocket, &readFds);								// on ajoute le socket server : quand select() indique que listenSocket est prêt en lecture c'est qu'un nouveau client essaie de se co sur ce socket server.
	int fdMax = _listenSocket; 										// on doit avoir le fd max pour select()

	for (size_t i = 0; i < _clients.size(); ++i) {
		if (_clients[i].isBot())
			continue;
		const int fd = _clients[i].getSocket();
		if (fd < 0 || fd >= FD_SETSIZE) {
			std::cout <<fd << " invalid fd for client " << _clients[i].getClientId() << std::endl;
			continue;
		}
		FD_SET(fd, &readFds);

		// write set: seulement si tu as du output en attente
		if (_clients[i].hasPendingOutput())
			FD_SET(fd, &writeFds);
		if (fd > fdMax)
			fdMax = fd;
	}

	struct timeval tv;
	tv.tv_sec = 15; 													// timeout optionnel : ici 5 secondes
	tv.tv_usec = 0;
	int err = ::select(fdMax + 1, &readFds, &writeFds, NULL, &tv); // bloque jusqu'à ce qu'un socket soit prêt. int select(int nfds, fd_set *readfds, fd_set *writefds, fd_set *exceptfds, struct timeval *timeout); check les ensembles de sockets à surveiller pour lecture, écriture, erreurs/événements exceptionnels, avec timeout comme durée max d'attente (infinie si NULL). nfds plus grand fd à surveiller +1. Retourne nombre de fds prêts
	if (err < 0) {
		if (errno == EINTR) {
			FD_ZERO(&readFds);
			FD_ZERO(&writeFds);
			return;
		}
		throw std::runtime_error("select() failed");
	}
	log::bannerLoop();
}
