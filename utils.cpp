#include "./utils.hpp"

bool isValidNick(std::string const & name)
{
    if (name.size() < 1 || name.size() > 9)
        return false;
    if (!std::isalpha(name[0]))
        return false;
    int i = 1;
    while (i < (int)name.size())
    {
        if (!(name[i] == '-' || name[i] == '_' || std::isalpha(static_cast<unsigned char>(name[i]))))
            return false;
        i++;
    }
    return true;
}

bool isValidUser(std::string const & name)
{
    if (name.size() < 1 || name.size() > 20)
        return false;
    if (!std::isalpha(name[0]))
        return false;
    int i = 1;
    while (i < (int)name.size())
    {
        if (!(name[i] == '-' || name[i] == '_' || std::isalpha(static_cast<unsigned char>(name[i]))))
            return false;
        i++;
    }
    return true;
}

bool isValidChannelName(std::string const & name)
{
    if (name.size() < 2 || name.size() > 50)
        return false;
    if (name[0] != '#')
        return false;
    int i = 1;
    while (i < (int)name.size())
    {
        if (!(name[i] == '-' || name[i] == '_' || std::isalnum(static_cast<unsigned char>(name[i]))))
            return false;
        i++;
    }
    return true;
}

bool isValidChannelPassword(std::string const & name)
{
    if (name.size() < 1 || name.size() > 50)
        return false;
    int i = 0;
    while (i < (int)name.size())
    {
        if (name[i] == '\0' || name[i] == ',' || std::isspace(static_cast<unsigned char>(name[i])))
            return false;
        i++;
    }
    return true;
}

int returnIntValue(const std::string & str)
{
    if (str.empty()) 
        return -1;

    unsigned long value = 0;
    int i = 0;
    if (str[0] == '+')
        i++;
    while (i < (int)str.size())
    {
        if (!isdigit(str[i])) 
            return -1;
        value = value * 10 + (str[i] - '0');
        if (value > std::numeric_limits<unsigned int>::max())
            return -1;
        i++;
    }
    return value;
}

std::vector<std::string> parseCommand(std::string const & command)
{
    std::vector<std::string> args;
    std::string::size_type pos = 0; // entier non signé pour représenter taille et position dans une chaîne
    std::string::size_type space;

    while (pos < command.size())
    {
        while (pos < command.size() && command[pos] == ' ')
            ++pos;
        if (pos >= command.size())
            break;
        if (command[pos] == ':') // si l'argument commence par ':', tout le reste est un seul argument
        {
            args.push_back(command.substr(pos));
            break;
        }
        space = command.find(' ', pos);
        if (space == std::string::npos)
        {
            args.push_back(command.substr(pos)); // dernier argument
            break;
        }
        args.push_back(command.substr(pos, space - pos));
        pos = space + 1;
    }
    return args;
}

bool sendMessage(Client const & user, std::string const & message)
{
    std::string fullMessage = message + "\r\n";
    ssize_t bytesSent = send(user.getSocket(), fullMessage.c_str(), fullMessage.size(), 0);
    if (bytesSent == -1)
        return false;
    return true;
};


bool sendMessageToUserGroup(std::vector<Client> const & group, std::string const & message)
{
    std::string fullMessage = message + "\r\n";
    std::vector<Client>::const_iterator it = group.begin();
    while (it != group.end())
    {
        ssize_t bytesSent = send(it->getSocket(), fullMessage.c_str(), fullMessage.size(), 0);
        if (bytesSent == -1)
            return false;
        ++it;
    }
    return true;
};


bool sendMessageToChannel(Client const & client, Channel const & channel, std::string const & type, std::string const & message)
{
    std::vector<Client> const & members = channel.getMembers();
    std::vector<Client>::const_iterator it = members.begin();
    while (it != members.end())
    {
        if (!(*it == client))
        {
            std::string fullMessage;
            if (message.empty())
                fullMessage = ":" + client.getNickname() + " " + type +  " " + channel.getName() + "\r\n";
            else
                fullMessage = ":" + client.getNickname() + " " + type +  " " + channel.getName() + " " + message + "\r\n";
            ssize_t bytesSent = send(it->getSocket(), fullMessage.c_str(), fullMessage.size(), 0);
            if (bytesSent == -1)
                return false;
        }
        ++it;
    }
    return true;
};