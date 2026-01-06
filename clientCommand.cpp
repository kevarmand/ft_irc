#include "./clientCommand.hpp"

void deleteClient(std::vector<Client> & clients, std::vector<Channel> & channels, int ind)
{
    std::vector<Channel>::iterator it = channels.begin();
    Client & client = clients[ind];
    while (it != channels.end())
    {
        if(it->deleteMember(client))
            std::cout << client.getNickname() << " deleted from channel " << it->getName() << std::endl;
        if (it->getMembers().empty())
            it = channels.erase(it);
        else
            ++it; // ne créée pas de copie temporaire à chaque boucle, plus optimal pour les conteneurs STL
    }
    int clientSocket = client.getSocket();
    close(clientSocket);
    std::cout << "Client " << clientSocket << " is disconnected"  << std::endl;
    clients.erase(clients.begin() + ind);
}

// IRC ne prend pas en compte les paramètres supplémentaires s'il y en a
// préfixe avec nom server dans les retours d'erreurs optionnel quand le user est enregistré mais bonne pratique de le mettre

void getClientsCommands(fd_set & readFds, std::vector<Client> & clients, std::vector<Channel> & channels, std::string const & serverPassword)
{
    int i = 0;
    while (i < (int)clients.size())
    {
        Client & client = clients[i];
        int clientSocket = client.getSocket();
        if (FD_ISSET(clientSocket, &readFds))
        {
            char buffer[1024];
            int bit = 0;
            while (bit < 1024)
            {
                buffer[bit] = '\0';
                bit++;
            }

            int bytesReceived = recv(clientSocket, buffer, sizeof(buffer), 0); // int recv(int sock, void *buf, size_t len, int flags);
            if (bytesReceived <= 0) // le client s'est déconnecté
            {
                deleteClient(clients, channels, i);
                continue; // pas d'incrémentation avant continue car on veut de nouveau traiter le client d'indice i vu que celui là a été supprimé
            }
            client.getBuffer().append(buffer, bytesReceived);
            size_t pos;
            std::string & clientBuffer = client.getBuffer();
            while ((pos = clientBuffer.find("\n")) != std::string::npos)
            {
                std::string command;
                if (pos != 0 && clientBuffer[pos - 1] == '\r')
                    command = clientBuffer.substr(0, pos - 1);
                else
                    command = clientBuffer.substr(0, pos);
                clientBuffer.erase(0, pos + 1);
                
                command.erase(0, command.find_first_not_of(" \r\n"));
                command.erase(command.find_last_not_of(" \r\n") + 1);
                std::vector<std::string> args = parseCommand(command);
                if (args.empty())
                    continue;
                
                if (args[0] == "CAP")
                {
                    if (args.size() > 1)
                    {
                        if (args[1] == "LS")
                            sendMessage(client, "CAP * LS"); // fonctionnalités supportées. Ex : notifier les invitations, voir ses propres messages 
                        if (args[1] == "REQ" && args.size() > 2)
                        {
                            std::string reqCaps;
                            int i = 2;
                            while (i < (int)args.size())
                            {
                                std::string cap = args[i];
                                if (i == 2 && !cap.empty() && cap[0] == ':')
                                    cap.erase(0,1);
                                if (!reqCaps.empty())
                                    reqCaps += " ";
                                reqCaps += cap;
                                i++;
                            }
                            sendMessage(client, "CAP * NAK :" + reqCaps); // fonctionnalités spécifiques
                        }
                        if (args[1] == "END")
                        {
                            client.setCapEnd();
                            if (client.getAuthenticatedStatus() && !(client.getNickname().empty())
                                && !(client.getUsername().empty()) && !(client.getRegisteredStatus()))
                            {
                                client.setRegistered();
                                sendMessage(client, ":OhYeahServer 001 " + client.getNickname() + " :Welcome to the IRC network");
                            }
                        }
                    }
                    continue;
                }
                
                if (args[0] == "PASS")
                {
                    if (args.size() < 2)
                    {
                        sendMessage(client, ":OhYeahServer 461 PASS :Not enough parameters");
                        continue;
                    }
                    if (client.getAuthenticatedStatus())
                    {
                        sendMessage(client, ":OhYeahServer 462 :You may not reregister");
                        continue;
                    }
                    std::string commandPassword = args[1];
                    if (commandPassword != serverPassword)
                    {
                        sendMessage(client, "Wrong password");
                        close(client.getSocket());
                        clients.erase(clients.begin() + i);
                        goto nextClient;
                    }
                    client.setAuthenticated();
                    if (client.getAuthenticatedStatus() && !(client.getNickname().empty())
                        && !(client.getUsername().empty()) && client.getCapEnd() && !(client.getRegisteredStatus()))
                    {
                        client.setRegistered();
                        sendMessage(client, ":OhYeahServer 001 " + client.getNickname() + " :Welcome to the IRC network");
                    }
                    continue;
                }
                
                if (args[0] == "NICK")
                {
                    if (args.size() < 2)
                    {
                        sendMessage(client, ":OhYeahServer 461 NICK :Not enough parameters");
                        continue;
                    }
                    if (!client.getNickname().empty())
                    {
                        sendMessage(client, ":OhYeahServer 462 :You may not reregister");
                        continue;
                    }
                    std::string nickname = args[1];
                    if (!isValidNick(nickname))
                    {
                        sendMessage(client, ":OhYeahServer 432 :Erroneous nickname");
                        continue;
                    }
                    int j = 0;
                    int alreadyInUse = 0;
                    while (j < (int)clients.size())
                    {
                        if (clients[j].getNickname() == nickname)
                        {
                            sendMessage(client, ":OhYeahServer 433 :Nickname in use");
                            alreadyInUse = 1;
                            break;
                        }
                        j++;
                    }
                    if(alreadyInUse == 1)
                        continue;
                    client.setNickname(args[1]);

                    if (client.getAuthenticatedStatus() && !(client.getNickname().empty())
                        && !(client.getUsername().empty()) && client.getCapEnd() && !(client.getRegisteredStatus()))
                    {
                        client.setRegistered();
                        sendMessage(client, ":OhYeahServer 001 " + client.getNickname() + " :Welcome to the IRC network");
                    }
                    continue;
                }

                if (args[0] == "USER") // simplification format : USER <username>, on ignore le :<realname>
                {
                    if (args.size() < 2 || !isValidUser(args[1]))
                    {
                        sendMessage(client, ":OhYeahServer 461 USER :Not enough parameters");
                        continue;
                    }
                    if (!client.getUsername().empty())
                    {
                        sendMessage(client, ":OhYeahServer 462 :You may not reregister");
                        continue;
                    }
                    std::string username = args[1];
                    client.setUsername(username);

                    if (client.getAuthenticatedStatus() && !(client.getNickname().empty())
                        && !(client.getUsername().empty()) && client.getCapEnd() && !(client.getRegisteredStatus()))
                    {
                        client.setRegistered();
                        sendMessage(client, ":OhYeahServer 001 " + client.getNickname() + " :Welcome to the IRC network");
                    }
                    continue;
                }

                if (args[0] == "QUIT")
                {
                    std::string quitMessage;
                    if (args.size() > 1 && args[1][0] == ':')
                        quitMessage = ":" + client.getNickname() + " QUIT " + args[1];
                    else
                        quitMessage = ":" + client.getNickname() + " QUIT " + ":Client disconnected";
                    int k = 0;
                    while (k < (int)clients.size())
                    {
                        Client & clientMaybeInTouch = clients[k];
                        if (client.getNickname() == clientMaybeInTouch.getNickname())
                        {
                            ++k;
                            continue;
                        }
                        std::vector<Channel>::iterator it = channels.begin();
                        while (it != channels.end())
                        {
                            if (it->findUser(client, it->getMembers()) && it->findUser(clientMaybeInTouch, it->getMembers()))
                            {
                                sendMessage(clientMaybeInTouch, quitMessage);
                                break;
                            }
                            ++it;
                        }
                        ++k;
                    }
                    deleteClient(clients, channels, i);
                    goto nextClient;
                }
                
                if (!(client.getRegisteredStatus()))
                {
                    sendMessage(client, ":OhYeahServer 451 :You have not registered");
                    continue;
                }

                if (args[0] == "PING")
                {
                    if (args.size() > 1 && args[1][0] == ':')
                        sendMessage(client, "PONG " + args[1]);
                    else
                        sendMessage(client, "PONG");
                    continue;
                }

                if (args[0] == "JOIN")
                {
                    if (args.size() < 2)
                    {
                        sendMessage(client, ":OhYeahServer 461 JOIN :Not enough parameters");
                        continue;
                    }
                    if (!isValidChannelName(args[1]))
                    {
                        sendMessage(client, ":OhYeahServer 403 :No such channel");
                        continue;
                    }
                    std::vector<Channel>::iterator it = channels.begin();
                    int stopCommand = 0;
                    while (it != channels.end())
                    {
                        Channel & channel = *it;
                        if (channel.getName() == args[1])
                        {
                            if (channel.findUser(client, channel.getMembers()))
                            {
                                stopCommand = 1;
                                break;
                            }
                            if (channel.getPasswordRequired() && (args.size() < 3 || !(channel.comparePassword(args[2]))))
                            {
                                sendMessage(client, ":OhYeahServer 475 :Bad channel key (+k)");
                                stopCommand = 1;
                                break;
                            }
                            if (channel.getInviteOnly())
                            {
                                if (channel.findUser(client, channel.getGuests()))
                                    channel.deleteGuest(client);
                                else
                                {
                                    sendMessage(client, ":OhYeahServer 473 :Invite only (+i)");
                                    stopCommand = 1;
                                    break;
                                }
                            }
                            if (channel.getIsLimit() && (int)channel.getMembers().size() >= channel.getLimit())
                            {
                                sendMessage(client, ":OhYeahServer 471 :Channel is full (+l)");
                                stopCommand = 1;
                                break;
                            }
                            if (channel.getMembers().empty())
                                channel.giveOperatorStatus(client);
                            channel.addMember(client);
                            std::string joinMessage = ":" + client.getNickname() + " JOIN " + channel.getName();
                            sendMessageToUserGroup(channel.getMembers(), joinMessage);
                            std::string topicMessage;
                            if (!(channel.getTopic().empty()))
                                topicMessage = ":OhYeahServer 332 " + client.getNickname() + " " + channel.getName() + " :" + channel.getTopic();
                            else
                                topicMessage = ":OhYeahServer 331 " + client.getNickname() + " " + channel.getName() + " :No topic is set" ;
                            sendMessage(client, topicMessage);

                            std::string namesMessage = ":OhYeahServer 353 " + client.getNickname();
                            if (channel.getInviteOnly())
                                namesMessage += " * ";
                            else
                                namesMessage += " = ";
                            namesMessage += channel.getName() + " :";
                            std::vector<Client> members = channel.getMembers();
                            std::vector<Client>::iterator iterator = members.begin();
                            while (iterator != members.end())
                            {
                                Client & user = *iterator;
                                if (channel.findUser(user, channel.getOperators()))
                                    namesMessage += "@";
                                namesMessage += user.getNickname() + " ";
                                ++iterator;
                            }
                            sendMessage(client, namesMessage);
                            std::string endOfNamesMessage = ":OhYeahServer 366 " + client.getNickname() + " " + channel.getName() + " :End of /NAMES list";
                            sendMessage(client, endOfNamesMessage);
                            stopCommand = 1;
                            break;
                        }
                        ++it;
                    }
                    if (stopCommand == 1)
                        continue;

                    Channel newChannel(args[1]);
                    if (args.size() > 2)
                    {
                        if (isValidChannelPassword(args[2]))
                        {
                            newChannel.setPasswordRequired();
                            newChannel.setPassword(args[2]);
                        }
                        else
                        {
                            sendMessage(client, ":OhYeahServer 475 :Bad channel key (+k)");
                            continue;
                        }
                    }
                    newChannel.addMember(client);
                    newChannel.giveOperatorStatus(client);
                    channels.push_back(newChannel);
                    std::string joinMessage = client.getNickname() + " JOIN " + newChannel.getName();
                    sendMessage(client, joinMessage);
                    std::string topicMessage = ":OhYeahServer 331 " + client.getNickname() + " " + newChannel.getName() + " :No topic is set" ;
                    sendMessage(client, topicMessage);
                    std::string namesMessage = ":OhYeahServer 353 " + client.getNickname() + " = " + newChannel.getName() + " :@" + client.getNickname();
                    sendMessage(client, namesMessage);
                    std::string endOfNamesMessage = ":OhYeahServer 366 " + client.getNickname() + " " + newChannel.getName() + " :End of /NAMES list";
                    sendMessage(client, endOfNamesMessage);
                    continue;
                }

                if (args[0] == "PRIVMSG")
                {
                    if (args.size() < 3)
                    {
                        sendMessage(client, ":OhYeahServer 461 PRIVMSG :Not enough parameters");
                        continue;
                    }
                    if (args[1][0] == '#')
                    {
                        std::vector<Channel>::iterator channelIt = channels.begin();
                        while (channelIt != channels.end())
                        {
                            if (channelIt->getName() == args[1])
                                break ;
                            ++channelIt;
                        }
                        if (channelIt == channels.end())
                        {
                            sendMessage(client, ":OhYeahServer 401 :No such nick/channel");
                            continue;
                        }

                        std::vector<Client> const & channelMembers = channelIt->getMembers();
                        std::vector<Client>::const_iterator clientIt = channelMembers.begin();
                        while (clientIt != channelMembers.end())
                        {
                            if (*clientIt == client)
                                break ;
                            ++clientIt;
                        }
                        if (clientIt == channelMembers.end())
                        {
                            sendMessage(client, ":OhYeahServer 404 :Cannot send to channel");
                            continue;
                        }
                        if (args[2][0] != ':' || args[2].size() < 2)
                        {
                            sendMessage(client, ":OhYeahServer 412 :No text to send");
                            continue;
                        }
                        sendMessageToChannel(client, *channelIt, "PRIVMSG", args[2]);
                        continue;
                    }
                    else
                    {
                        std::vector<Client>::iterator it = clients.begin();
                        while (it != clients.end())
                        {
                            if (it->getNickname() == args[1])
                                break ;
                            ++it;
                        }
                        if (it == clients.end())
                        {
                            sendMessage(client, ":OhYeahServer 401 :No such nick/channel");
                            continue;
                        }
                        if (args[2][0] != ':' || args[2].size() < 2)
                        {
                            sendMessage(client, ":OhYeahServer 412 :No text to send");
                            continue;
                        }
                        sendMessage(*it, ":" + client.getNickname() + " PRIVMSG " + it->getNickname() + " " + args[2]);
                        continue;
                    }
                }
                if (args[0] == "PART")
                {
                    if (args.size() < 2)
                    {
                        sendMessage(client, ":OhYeahServer 461 PART :Not enough parameters");
                        continue;
                    }
                    std::vector<Channel>::iterator channelIt = channels.begin();
                    if (args[1][0] != '#')
                        channelIt = channels.end();
                    while (channelIt != channels.end())
                    {
                        if (channelIt->getName() == args[1])
                            break ;
                        ++channelIt;
                    }
                    if (channelIt == channels.end())
                    {
                        sendMessage(client, ":OhYeahServer 403 :No such channel");
                        continue;
                    }
                    std::vector<Client> const & channelMembers = channelIt->getMembers();
                    std::vector<Client>::const_iterator clientIt = channelMembers.begin();
                    while (clientIt != channelMembers.end())
                    {
                        if (*clientIt == client)
                            break ;
                        ++clientIt;
                    }
                    if (clientIt == channelMembers.end())
                    {
                        sendMessage(client, ":OhYeahServer 442 :You're not on that channel");
                        continue;
                    }
                    if (args.size() < 3 || args[2].empty() || args[2][0] != ':' || args[2].size() < 2)
                        sendMessageToChannel(client, *channelIt, "PART", "");
                    else
                        sendMessageToChannel(client, *channelIt, "PART", args[2]);
                    channelIt->deleteMember(client);
                    if (channelIt->getMembers().empty())
                        channels.erase(channelIt);
                    continue;
                }
                if (args[0] == "KICK")
                {
                    if (args.size() < 3)
                    {
                        sendMessage(client, ":OhYeahServer 461 KICK :Not enough parameters");
                        continue;
                    }
                    std::vector<Channel>::iterator channelIt = channels.begin();
                    if (args[1][0] != '#')
                        channelIt = channels.end();
                    while (channelIt != channels.end())
                    {
                        if (channelIt->getName() == args[1])
                            break ;
                        ++channelIt;
                    }
                    if (channelIt == channels.end())
                    {
                        sendMessage(client, ":OhYeahServer 403 :No such channel");
                        continue;
                    }
                    std::vector<Client> const & channelMembers = channelIt->getMembers();
                    std::vector<Client>::const_iterator clientIt = channelMembers.begin();
                    while (clientIt != channelMembers.end())
                    {
                        if (*clientIt == client)
                            break ;
                        ++clientIt;
                    }
                    if (clientIt == channelMembers.end())
                    {
                        sendMessage(client, ":OhYeahServer 442 :You're not on that channel");
                        continue;
                    }
                    std::vector<Client> const & channelOperators = channelIt->getOperators();
                    std::vector<Client>::const_iterator operatorIt = channelOperators.begin();
                    while (operatorIt != channelOperators.end())
                    {
                        if (*operatorIt == client)
                            break ;
                        ++operatorIt;
                    }
                    if (operatorIt == channelOperators.end())
                    {
                        sendMessage(client, ":OhYeahServer 482 :You're not channel operator");
                        continue;
                    }
                    std::vector<Client>::const_iterator clientToKickIt = channelMembers.begin();
                    while (clientToKickIt != channelMembers.end())
                    {
                        if (clientToKickIt->getNickname() == args[2])
                            break ;
                        ++clientToKickIt;
                    }
                    if (clientToKickIt == channelMembers.end())
                    {
                        sendMessage(client, ":OhYeahServer 441 :They aren't on that channel");
                        continue;
                    }
                    std::string kickMessage;
                    if (args[2] == client.getNickname())
                        kickMessage = "KICK " + channelIt->getName() + " " + args[2];
                    else
                        kickMessage = ":" + client.getNickname() + " KICK " + channelIt->getName() + " " + args[2];
                    if (args[3].empty() || args[3][0] != ':' || args[3].size() < 2)
                        kickMessage += " " + args[3];
                    sendMessageToUserGroup(channelIt->getMembers(), kickMessage);
                    channelIt->deleteMember(*clientToKickIt);
                    continue;
                }
                if (args[0] == "INVITE")
                {
                    if (args.size() < 3)
                    {
                        sendMessage(client, ":OhYeahServer 461 INVITE :Not enough parameters");
                        continue;
                    }
                    std::vector<Client>::iterator clientIt = clients.begin();
                    while (clientIt != clients.end())
                    {
                        if (clientIt->getNickname() == args[1])
                            break ;
                        ++clientIt;
                    }
                    if (clientIt == clients.end())
                    {
                        sendMessage(client, ":OhYeahServer 401 :No such nick/channel");
                        continue;
                    }
                    std::vector<Channel>::iterator channelIt = channels.begin();
                    if (args[1][0] != '#')
                        channelIt = channels.end();
                    while (channelIt != channels.end())
                    {
                        if (channelIt->getName() == args[2])
                            break ;
                        ++channelIt;
                    }
                    if (channelIt == channels.end())
                    {
                        sendMessage(client, ":OhYeahServer 403 :No such channel");
                        continue;
                    }
                    std::vector<Client> const & channelMembers = channelIt->getMembers();
                    std::vector<Client>::const_iterator membersIt = channelMembers.begin();
                    while (membersIt != channelMembers.end())
                    {
                        if (*membersIt == client)
                            break ;
                        ++membersIt;
                    }
                    if (membersIt == channelMembers.end())
                    {
                        sendMessage(client, ":OhYeahServer 442 :You're not on that channel");
                        continue;
                    }
                    if (channelIt->getInviteOnly())
                    {
                        std::vector<Client> const & channelOperators = channelIt->getOperators();
                        std::vector<Client>::const_iterator operatorIt = channelOperators.begin();
                        while (operatorIt != channelOperators.end())
                        {
                            if (*operatorIt == client)
                                break ;
                            ++operatorIt;
                        }
                        if (operatorIt == channelOperators.end())
                        {
                            sendMessage(client, ":OhYeahServer 482 :You're not channel operator");
                            continue;
                        }
                    }
                    std::vector<Client>::const_iterator clientToInviteIt = channelMembers.begin();
                    while (clientToInviteIt != channelMembers.end())
                    {
                        if (clientToInviteIt->getNickname() == args[1])
                            break ;
                        ++clientToInviteIt;
                    }
                    if (clientToInviteIt != channelMembers.end())
                    {
                        sendMessage(client, ":OhYeahServer 443 :is already on channel");
                        continue;
                    }
                    channelIt->addGuest(*clientToInviteIt);
                    std::string inviteMessage = ":" + client.getNickname() + " INVITE " + args[1] + " :" + args[2];
                    sendMessage(*clientToInviteIt, inviteMessage);
                    sendMessage(client, ":OhYeahServer 341 " + client.getNickname() + " " + args[1] + " " + args[2]);
                    continue;
                }
                if (args[0] == "TOPIC")
                {
                    if (args.size() < 2)
                    {
                        sendMessage(client, ":OhYeahServer 461 TOPIC :Not enough parameters");
                        continue;
                    }
                    std::vector<Channel>::iterator channelIt = channels.begin();
                    if (args[1][0] != '#')
                        channelIt = channels.end();
                    while (channelIt != channels.end())
                    {
                        if (channelIt->getName() == args[2])
                            break ;
                        ++channelIt;
                    }
                    if (channelIt == channels.end())
                    {
                        sendMessage(client, ":OhYeahServer 403 :No such channel");
                        continue;
                    }
                    std::vector<Client> const & channelMembers = channelIt->getMembers();
                    std::vector<Client>::const_iterator membersIt = channelMembers.begin();
                    while (membersIt != channelMembers.end())
                    {
                        if (*membersIt == client)
                            break ;
                        ++membersIt;
                    }
                    if (membersIt == channelMembers.end())
                    {
                        sendMessage(client, ":OhYeahServer 442 :You're not on that channel");
                        continue;
                    }
                    if (args.size() == 2 || args[2][0] != ':')
                    {
                        if (channelIt->getTopic().empty())
                        {
                            sendMessage(client, ":OhYeahServer 331 " + client.getNickname() + " " + channelIt->getName() + " :No topic is set");
                            continue;
                        }
                        else
                        {
                            sendMessage(client, ":OhYeahServer 332 " + client.getNickname() + " " + channelIt->getName() + " :" + channelIt->getTopic());
                            continue;
                        }
                    }
                    if (channelIt->getTopicRestriction())
                    {
                        std::vector<Client> const & channelOperators = channelIt->getOperators();
                        std::vector<Client>::const_iterator operatorIt = channelOperators.begin();
                        while (operatorIt != channelOperators.end())
                        {
                            if (*operatorIt == client)
                                break ;
                            ++operatorIt;
                        }
                        if (operatorIt == channelOperators.end())
                        {
                            sendMessage(client, ":OhYeahServer 482 :You're not channel operator");
                            continue;
                        }
                    }
                    std::string newTopic = channelIt->getTopic().substr(1);
                    channelIt->setTopic(newTopic);
                    sendMessageToUserGroup(channelIt->getMembers(), ":" + client.getNickname() + " TOPIC " + channelIt->getName() + " :" + channelIt->getTopic());
                }
                if (args[0] == "MODE")
                {
                    if (args.size() < 3)
                    {
                        sendMessage(client, ":OhYeahServer 461 MODE :Not enough parameters");
                        continue;
                    }
                    std::vector<Channel>::iterator channelIt = channels.begin();
                    if (args[1][0] != '#')
                        channelIt = channels.end();
                    while (channelIt != channels.end())
                    {
                        if (channelIt->getName() == args[1])
                            break ;
                        ++channelIt;
                    }
                    if (channelIt == channels.end())
                    {
                        sendMessage(client, ":OhYeahServer 403 :No such channel");
                        continue;
                    }
                    std::vector<Client> const & channelMembers = channelIt->getMembers();
                    std::vector<Client>::const_iterator membersIt = channelMembers.begin();
                    while (membersIt != channelMembers.end())
                    {
                        if (*membersIt == client)
                            break ;
                        ++membersIt;
                    }
                    if (membersIt == channelMembers.end())
                    {
                        sendMessage(client, ":OhYeahServer 442 :You're not on that channel");
                        continue;
                    }
                    if (args[2].size() != 2 || !(args[2][0] == '+' || args[2][0] == '-') || !(args[2][1] == 'i' || args[2][1] == 't' || args[2][1] == 'k' || args[2][1] == 'o' || args[2][1] == 'l'))
                    {
                        sendMessage(client, ":OhYeahServer 472 :is unknown mode char to me");
                        continue;
                    }
                    std::vector<Client> const & channelOperators = channelIt->getOperators();
                    std::vector<Client>::const_iterator operatorIt = channelOperators.begin();
                    while (operatorIt != channelOperators.end())
                    {
                        if (*operatorIt == client)
                            break ;
                        ++operatorIt;
                    }
                    if (operatorIt == channelOperators.end())
                    {
                        sendMessage(client, ":OhYeahServer 482 :You're not channel operator");
                        continue;
                    }
                    if (args[2] == "+i")
                    {
                        channelIt->setInviteOnly();
                        sendMessageToUserGroup(channelMembers, ":" + client.getNickname() + " MODE " + channelIt->getName() + " " + args[2]);
                        continue;
                    }
                    if (args[2] == "-i")
                    {
                        channelIt->removeInviteOnly();
                        sendMessageToUserGroup(channelMembers, ":" + client.getNickname() + " MODE " + channelIt->getName() + " " + args[2]);
                        continue;
                    }
                    if (args[2] == "+t")
                    {
                        channelIt->setTopicRestriction();
                        continue;
                    }
                    if (args[2] == "-t")
                    {
                        channelIt->removeTopicRestriction();
                        continue;
                    }
                    if (args[2] == "+k")
                    {
                        if (args.size() < 4)
                        {
                            sendMessage(client, ":OhYeahServer 461 MODE :Not enough parameters");
                            continue;
                        }
                        if (!isValidChannelPassword(args[3]))
                        {
                            sendMessage(client, ":OhYeahServer 475 :Bad channel key (+k)");
                            continue;
                        }
                        channelIt->setPasswordRequired();
                        channelIt->setPassword(args[3]);
                        sendMessage(client, ":OhYeahServer MODE " + channelIt->getName() + " " + args[2]);
                        continue;
                    }
                    if (args[2] == "-k")
                    {
                        channelIt->removePasswordRequired();
                        sendMessage(client, ":OhYeahServer MODE " + channelIt->getName() + " " + args[2]);
                        continue;
                    }
                    if (args[2] == "+o" || args[2] == "-o")
                    {
                        if (args.size() < 4)
                        {
                            sendMessage(client, ":OhYeahServer 461 MODE :Not enough parameters");
                            continue;
                        }
                        std::vector<Client>::const_iterator membersIt = channelMembers.begin();
                        while (membersIt != channelMembers.end())
                        {
                            if (membersIt->getNickname() == args[3])
                                break ;
                            ++membersIt;
                        }
                        if (membersIt == channelMembers.end())
                        {
                            sendMessage(client, ":OhYeahServer 401 :No such nick/channel");
                            continue;
                        }
                        if (args[2] == "+o")
                            channelIt->giveOperatorStatus(*membersIt);
                        if (args[2] == "-o")
                            channelIt->removeOperatorStatus(*membersIt);
                        sendMessageToUserGroup(channelMembers, ":" + client.getNickname() + " MODE " + channelIt->getName() + " " + args[2] + " " + args[3]);
                        continue;
                    }
                    if (args[2] == "+l")
                    {
                        if (args.size() < 4)
                        {
                            sendMessage(client, ":OhYeahServer 461 MODE :Not enough parameters");
                            continue;
                        }
                        int limit = returnIntValue(args[3]);
                        if (limit == -1)
                        {
                            sendMessage(client, ":OhYeahServer 402 :Invalid user limit");
                            continue;
                        }
                        channelIt->setLimit(limit);
                        sendMessage(client, ":OhYeahServer MODE " + channelIt->getName() + " " + args[2]);
                        continue;
                    }
                    if (args[2] == "-l")
                    {
                        channelIt->removeLimit();
                        sendMessage(client, ":OhYeahServer MODE " + channelIt->getName() + " " + args[2]);
                        continue;
                    }
                }
            }

            size_t buffMaxSize = 4096;
            if (clientBuffer.size() > buffMaxSize)
            {
                std::cerr << "Client buffer overflow, buffer is cleared." << std::endl;
                clientBuffer.clear();
            }
        }
        ++i;
        nextClient: ;
    }
}

