#ifndef CHANNEL_H
#define CHANNEL_H

#include "./Client.hpp"
#include <string>
#include <vector>
#include <cstdio>

class Channel
{
    public:
        Channel();
        Channel(std::string const & name);
        Channel(Channel const & channel);
        Channel & operator=(Channel const & channel);
        bool operator==(Channel const & channel) const;
        ~Channel();

        std::string const & getName(void) const;

        std::string const & getTopic(void) const;
        bool setTopic(std::string const & topic);

        std::vector<Client> const & getMembers(void) const;
        bool addMember(Client const & user);
        bool deleteMember(Client const & user);

        std::vector<Client> const & getOperators(void) const;
        bool giveOperatorStatus(Client const & user);
        bool removeOperatorStatus(Client const & user);

        std::vector<Client> const & getGuests(void) const;
        bool addGuest(Client const & user);
        bool deleteGuest(Client const & user);

        bool getInviteOnly(void) const;
        bool setInviteOnly(void);
        bool removeInviteOnly(void);

        bool getTopicRestriction(void) const;
        bool setTopicRestriction(void);
        bool removeTopicRestriction(void);

        bool getPasswordRequired(void) const;
        bool setPasswordRequired(void);
        bool removePasswordRequired(void);
        bool setPassword(std::string const & password);
        bool comparePassword(std::string const & password);

        bool getIsLimit(void) const;
        int getLimit(void) const;
        bool setLimit(int limit);
        bool removeLimit(void);

        bool findUser(Client const & user, std::vector<Client> const & tab) const;

    private :
        std::string name;
        std::string topic;
        std::vector<Client> members;
        std::vector<Client> operators;
        std::vector<Client> guests;
        bool inviteOnly;
        bool topicRestriction;
        bool passwordRequired;
        std::string password;
        int limit;
};

#endif
