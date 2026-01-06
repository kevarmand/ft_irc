#ifndef SERVERUTILS_H
#define SERVERUTILS_H

#include "./Client.hpp"
#include <fcntl.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <vector>
#include <sys/select.h>
#include <iostream>
#include <sstream>

int setNonBlocking(int fd);
int setPort(std::string const & portStr);
int setSocket();
int setServer(int port, int listenSocket);
int setSelect(fd_set & readFds, int listenSocket, std::vector<Client> const & clients);
int getNewClient(fd_set & readFds, int listenSocket, std::vector<Client> & clients);

#endif