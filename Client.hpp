#ifndef CLIENT_H
#define CLIENT_H

#include <string>
#include <cstdio>

class Client
{
    public:
        Client();
        Client(int const socket);
        Client(Client const & ref);
        Client & operator=(Client const & ref);
        bool operator==(Client const & user) const;
        ~Client();

        int getSocket(void) const;
        std::string const & getUsername(void) const;
        bool setUsername(std::string const & username);
        std::string const & getNickname(void) const;
        void setNickname(std::string const & nickname);
        bool getAuthenticatedStatus(void) const;
        bool setAuthenticated(void);
        bool getRegisteredStatus(void) const;
        bool setRegistered(void);
        std::string & getBuffer(void);
        bool setBuffer(std::string const & buffer);
        bool getCapEnd() const;
        bool setCapEnd();

    private:
        int socket;
        std::string username;
        std::string nickname;
        bool authenticated;
        bool registered;
        std::string buffer;
        bool capEnd;
};

#endif

// Le buffer permet de reconstituer des commandes IRC complètes à partir d’un flux TCP qui peut être fragmenté ou regroupé arbitrairement