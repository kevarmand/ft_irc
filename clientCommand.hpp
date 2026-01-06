#ifndef CLIENTCOMMAND_H
#define CLIENTCOMMAND_H

#include "./Client.hpp"
#include "./Channel.hpp"
#include "./utils.hpp"
#include <iostream>
#include <unistd.h>
#include <vector>

void deleteClient(std::vector<Client> & clients, std::vector<Channel> & channels, int ind);
void getClientsCommands(fd_set & readFds, std::vector<Client> & clients, std::vector<Channel> & channels, std::string const & serverPassword);

#endif