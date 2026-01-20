#include "Channel.hpp"
#include "Client.hpp"

#include "clientIO.hpp"
#include "Server.hpp"
#include <signal.h>
#include <unistd.h>

int		check_args(int argc, char **argv, std::string& password, int *port);
bool	installServerSignals(void);

int main(int argc, char **argv) {
	int port ;
	std::string serverPassword;
	if (!check_args(argc, argv, serverPassword, &port))
		return 1;
	if (!installServerSignals()) {
		std::cerr << "Failed to install signal handlers" << std::endl;
		return 1;
	}
	try {
		Server server(port, serverPassword);
		server.run();
	}
	catch (const std::exception &e) {
		std::cerr << "Fatal error: " << e.what() << std::endl;
		return 1;
	}
	return 0;
}

// gerer signaux pour fermer sockets correctement
