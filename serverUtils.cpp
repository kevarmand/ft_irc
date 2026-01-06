#include "./serverUtils.hpp"

int setNonBlocking(int fd)
{
    int flags = fcntl(fd, F_GETFL, 0); // récupère les flags du socket
    if (flags < 0)
    {
        perror("Get falgs");
        return -1;
    }
    if (fcntl(fd, F_SETFL, flags | O_NONBLOCK) < 0) // met le flag non bloquant
    {
        perror("Non blocking");
        return -1;
    }
    return 0;
}

int setPort(std::string const & portStr)
{
    int port;
    std::stringstream portStream(portStr);
    portStream >> port;

    if (portStream.fail() || !portStream.eof())
    {
        std::cerr << "Invalid port" << std::endl;
        return -1;
    }
    return port;
}

int setSocket()
{
    int listenSocket = socket(AF_INET, SOCK_STREAM, 0); // socket tuyau communication entre le programme et le réseau. Fichier dans lequel on peut lire (recv) et écrire (send). AF_INET : adress family(AF), ici internet(INET). AF_INET = IPv4 donc adresse du style 127.0.0.1, ports de 0 à 65535. SOCK_STREAM : type de socket. Ici stream (flux continu) pour connexion avec données dans l'ordre. 0 : protocole par défaut. Avec AF_INET et SOCKSTREAM c'est automatiquement TCP
    if (listenSocket < 0)
    {
        perror("Listen socket");
        return -1;
    }

    int opt = 1; // 1 : activer l'option, 0 désactiver
    // réutiliser le port directement après avoir arrêté le serveur, relancé direct ou crash
    setsockopt(listenSocket, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt)); // int setsockopt(int socket, int level, int option_name, const void *option_value, socklen_t option_len);

    if (setNonBlocking(listenSocket) < 0)
    {
        perror("Set non blocking");
        return -1;
    }
    return listenSocket;
}

int setServer(int port, int listenSocket)
{
    sockaddr_in serverAddress = sockaddr_in(); // structure d'adresse de socket spécifique à IPv4, alors que sockaddr est générique. sockadress_in initialise tous les champs a 0
    serverAddress.sin_family = AF_INET; // IPv4
    serverAddress.sin_addr.s_addr = INADDR_ANY; // accepte connexions sur toutes les adresses IP de la machine (connexions internes 127.0.0.1 + réseau local ethernet 192.168.1.42 + wifi 192.168.1.55 + VPN 10.8.0.1). Si on remplace INADDR_ANY par "127.0.0.1" par ex on accepte que les co de cette machine
    serverAddress.sin_port = htons(port); // protocole TCP/IP exige que les entiers (ports et adresses IP) soient en big endian, alors que port est un entier en little endian (byte le plus significatif vient en premier)

    if (bind(listenSocket, (sockaddr *)&serverAddress, sizeof(serverAddress)) < 0)
    {
        perror("bind");
        return -1;
    } // associe le socket au port, sans bind le server ne peut pas écouter
    if (listen(listenSocket, 3) < 0)
    {
        perror("listen");
        return -1;
    } // backlog = 3 : nb de connexions max en attente avant que le serveur les accepte. Quand un client fait : connect(server_ip, port). Si le serveur n’a pas encore appelé accept(), la connexion est mise en file d’attente. Si pmus de co en attente que backlog le client reçoit ECONNREFUSED : co refusée
    return 0;
};

// un serveur réseau gère plusieurs connexions en même temps grâce à select() (ou poll(), kqueue() ou epoll()). select() suffit pour un petit server local

int setSelect(fd_set & readFds, int listenSocket, std::vector<Client> const & clients)
{
    FD_ZERO(&readFds); // on vide l'ensemble pour le reremplir à chaque boucle : select modifie le set. Donc on doit 
    FD_SET(listenSocket, &readFds); // on ajoute le socket server : quand select() indique que listenSocket est prêt en lecture c'est qu'un nouveau client essaie de se co sur ce socket server.
    int fdMax = listenSocket; // on doit avoi le fd max pour select()

    int i = 0;
    while (i < (int)clients.size())
    {
        int clientSocket = clients[i].getSocket();
        FD_SET(clientSocket, &readFds);
        if (clientSocket > fdMax)
            fdMax = clientSocket;
        i++;
    }
    if (select(fdMax + 1, &readFds, NULL, NULL, NULL) < 0) // bloque jusqu'à ce qu'un socket soit prêt. int select(int nfds, fd_set *readfds, fd_set *writefds, fd_set *exceptfds, struct timeval *timeout); check les ensembles de sockets à surveiller pour lecture, écriture, erreurs/événements exceptionnels, avec timeout comme durée max d'attente (infinie si NULL). nfds plus grand fd à surveiller +1. Retourne nombre de fds prêts
    {
        perror("select");
        return -1;
    }
    return 0;
};

int getNewClient(fd_set & readFds, int listenSocket, std::vector<Client> & clients)
{
    if (FD_ISSET(listenSocket, &readFds)) // si le socket server est prêt : nouveau client
    {
        sockaddr_in clientAddress;
        socklen_t addrLen = sizeof(clientAddress);
        int clientSocket = accept(listenSocket, (sockaddr*)&clientAddress, &addrLen); // créée un nouveau socket client
        if (clientSocket < 0)
        {
            perror("Client accept");
            return -1;
        }
        setNonBlocking(clientSocket);
        clients.push_back(Client(clientSocket));
        std::cout << "New connected client, socket : " << clientSocket << std::endl;
        return 0;
    }
    return 0;
}