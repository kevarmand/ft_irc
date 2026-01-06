#include "./Client.hpp"

Client::Client() : socket(-1), authenticated(false), registered(false), capEnd(false)
{};

Client::Client(int const socket)
    : socket(socket), authenticated(false), registered(false), capEnd(false)
{};

Client::Client(Client const & ref)
{
    *this = ref;
    return ;
};

Client & Client::operator=(Client const & ref)
{
    this->authenticated = ref.authenticated;
    this->registered = ref.registered;
    this->buffer = ref.buffer;
    this->nickname = ref.nickname;
    this->socket = ref.socket;
    this->username = ref.username;
    return *this;
};

bool Client::operator==(Client const & user) const
{
    if (this->nickname == user.nickname)
        return true;
    return false;
};

Client::~Client()
{};

int Client::getSocket(void) const
{
    return this->socket;
};

std::string const & Client::getUsername(void) const
{
    return this->username;
};

bool Client::setUsername(std::string const & username)
{
    if (!(this->username.empty()))
        return false;
    this->username = username;
    return true; 
};

std::string const & Client::getNickname(void) const
{
    return this->nickname;
};

void Client::setNickname(std::string const & nickname)
{
    this->nickname = nickname;
    return ;
};

bool Client::getAuthenticatedStatus(void) const
{
    return this->authenticated;
};

bool Client::setAuthenticated(void)
{
    if (this->authenticated)
        return false;
    this->authenticated = true;
    return true;
};

bool Client::getRegisteredStatus(void) const
{
    return this->registered;
};

bool Client::setRegistered(void)
{
    if (this->username.empty() || this->nickname.empty())
        return false;
    this->registered = true;
    return true;
};

std::string & Client::getBuffer(void)
{
    return this->buffer;
};

bool Client::setBuffer(std::string const & buffer)
{
    if (buffer.empty())
        return false;
    this->buffer = buffer;
    return true;
};

bool Client::getCapEnd() const
{
    return this->capEnd;
};

bool Client::setCapEnd()
{
    if (this->capEnd)
        return false;
    this->capEnd = true;
    return true;
};