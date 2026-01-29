#include "Server.hpp"
#include <stdexcept>
#include <unistd.h>     // close
#include <sys/socket.h> // socket, setsockopt
#include <netinet/in.h> // SOL_SOCKET, SO_REUSEADDR
#include <fcntl.h>      // fcntl
#include "log.hpp"

// //Legacy code to set non blocking socket :: Le sujet impose d'utiliser fcntl(fd, F_SETFL, O_NONBLOCK); sans aucun autre falg
// int setNonBlocking(int fd)
// {
// 	int flags = fcntl(fd, F_GETFL, 0); // récupère les flags du socket
// 	if (flags < 0)
// 	{
// 		perror("Get falgs");
// 		return -1;
// 	}
// 	if (fcntl(fd, F_SETFL, flags | O_NONBLOCK) < 0) // met le flag non bloquant
// 	{
// 		perror("Non blocking");
// 		return -1;
// 	}
// }

int Server::setNonBlocking(int fd) {
	if (fcntl(fd, F_SETFL, O_NONBLOCK) < 0) // met le flag non bloquant
		return -1;
	return 0;
}

int Server::setSocket() {
	// socket tuyau communication entre le programme et le réseau.
	// Fichier dans lequel on peut lire (recv) et écrire (send). AF_INET : adress family(AF), ici internet(INET). AF_INET = IPv4 donc adresse du style 127.0.0.1, ports de 0 à 65535. SOCK_STREAM : type de socket. Ici stream (flux continu) pour connexion avec données dans l'ordre. 0 : protocole par défaut. Avec AF_INET et SOCKSTREAM c'est automatiquement TCP
	const int listenSocket = ::socket(AF_INET, SOCK_STREAM, 0);
	if (listenSocket < 0 || listenSocket >= FD_SETSIZE)
		throw std::runtime_error("socket() failed");
	log::sockOpen(listenSocket);
	int opt = 1; // 1 : activer l'option, 0 désactiver l'option
	// réutiliser le port directement après avoir arrêté le serveur, relancé direct ou crash
	if (::setsockopt(listenSocket, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt)) < 0) {	// int setsockopt(int socket, int level, int option_name, const void *option_value, socklen_t option_len);
		::close(listenSocket);
		throw std::runtime_error("setsockopt(SO_REUSEADDR) failed");
	}
	if (setNonBlocking(listenSocket) < 0) {
		::close(listenSocket);
		throw std::runtime_error("setNonBlocking(listenSocket) failed");
	}

	return listenSocket;
}

void Server::setServer() {
	sockaddr_in serverAddress = sockaddr_in(); // structure d'adresse de socket spécifique à IPv4, alors que sockaddr est générique. sockadress_in initialise tous les champs a 0
	serverAddress.sin_family = AF_INET; // IPv4
	serverAddress.sin_addr.s_addr = INADDR_ANY; // accepte connexions sur toutes les adresses IP de la machine (connexions internes 127.0.0.1 + réseau local ethernet 192.168.1.42 + wifi 192.168.1.55 + VPN 10.8.0.1). Si on remplace INADDR_ANY par "127.0.0.1" par ex on accepte que les co de cette machine
	serverAddress.sin_port = htons(_port); // protocole TCP/IP exige que les entiers (ports et adresses IP) soient en big endian, alors que port est un entier en little endian (byte le plus significatif vient en premier)

	if (bind(_listenSocket, (sockaddr *)&serverAddress, sizeof(serverAddress)) < 0) {
		close (_listenSocket);
		throw std::runtime_error("bind() failed");
	}
	// associe le socket au port, sans bind le server ne peut pas écouter
	if (listen(_listenSocket, 3) < 0) {
		close (_listenSocket);
		throw std::runtime_error("listen() failed");
	}
	// backlog = 3 : nb de connexions max en attente avant que le serveur les accepte. Quand un client fait : connect(server_ip, port). Si le serveur n’a pas encore appelé accept(), la connexion est mise en file d’attente. Si pmus de co en attente que backlog le client reçoit ECONNREFUSED : co refusée
}
