#include "Channel.hpp"
#include "Client.hpp"

#include "clientIO.hpp"
#include "Server.hpp"
#include <signal.h>
#include <unistd.h>

int check_args(int argc, char **argv, std::string& password, int *port);

volatile sig_atomic_t	g_running = 1;

int main(int argc, char **argv) {
	int port ;
	std::string serverPassword;
	if (!check_args(argc, argv, serverPassword, &port))
		return 1;

	signal(SIGPIPE, SIG_IGN); // on ignore SIGPIPE pour éviter un crash quand on send sur un socket fermé. SIGPIPE est un signal envoyé par le kernel à un processus lorsqu’il tente d’écrire sur un socket ou un pipe fermé par l’autre côté, il ferme le programme.
	// la meme chose avec sigint
	//signal(SIGINT, SIG_IGN); // on ignore SIGINT pour éviter un crash quand on fait ctrl+c dans le terminal du serveur. On devrait gérer proprement la fermeture du serveur à la place.
	try {
		Server server(port, serverPassword);
		server.run();
	}
	catch (const std::exception &e) {
		std::cerr << "Fatal error: " << e.what() << std::endl;
		return 1;
	}
	// TODO tous les free ( delete tous les users encore actifs) //doit etre fais dans le destructeur du server
	return 0;
}

// gerer signaux pour fermer sockets correctement
