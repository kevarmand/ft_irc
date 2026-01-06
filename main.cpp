#include "./Channel.hpp"
#include "./Client.hpp"
#include "./utils.hpp"
#include "./serverUtils.hpp"
#include "./clientCommand.hpp"

#include <signal.h>
#include <unistd.h>

int main(int argc, char **argv)
{
    if (argc != 3)
    {
        std::cerr << "Expected format : ./ircserv <port> <password>" << std::endl;
        return 1;
    }

    int port = setPort(argv[1]);
    if (port < 0)
        return 1;

    std::string serverPassword = argv[2];

    signal(SIGPIPE, SIG_IGN); // on ignore SIGPIPE pour éviter un crash quand on send sur un socket fermé. SIGPIPE est un signal envoyé par le kernel à un processus lorsqu’il tente d’écrire sur un socket ou un pipe fermé par l’autre côté, il ferme le programme.

    int listenSocket = setSocket();
    if (listenSocket < 0)
        return 1;
    
    if (setServer(port, listenSocket) < 0)
        return 1;

    std::vector<Client> clients;
    std::vector<Channel> channels;
    fd_set readFds; // ensemble des sockets en lecture surveillés par select()

    while (true)
    {
        if(setSelect(readFds, listenSocket, clients) < 0)
            break;

        if (getNewClient(readFds, listenSocket, clients) < 0)
            break;

        getClientsCommands(readFds, clients, channels, serverPassword);

        int i = 0;
        while (i < (int)clients.size())
        {
            std::cout << "socket : " << clients[i].getSocket() << std::endl;
            std::cout << "auth : " << clients[i].getAuthenticatedStatus() << std::endl;
            std::cout << "nick : " << clients[i].getNickname() << std::endl;
            std::cout << "user : " << clients[i].getUsername() << std::endl;
            std::cout << "registered : " << clients[i].getRegisteredStatus() << std::endl << std::endl;
            i++;
        }
        
    }
    close(listenSocket);
    return 0;
}

// gerer signaux pour fermer sockets correctement
