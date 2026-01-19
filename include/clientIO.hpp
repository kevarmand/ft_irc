#ifndef CLIENTIO_HPP
#define CLIENTIO_HPP



#include <iostream>
#include <unistd.h>
#include <vector>
#include <sys/socket.h>

class Client;


bool deliverLine(Client &user, const std::string &msg);

#endif