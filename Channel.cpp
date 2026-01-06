#include "./Channel.hpp"

#include <algorithm>
#include <sys/socket.h>

Channel::Channel() : inviteOnly(false), topicRestriction(false), passwordRequired(false), limit(-1)
{};

Channel::Channel(std::string const & name) : name(name), inviteOnly(false), topicRestriction(false), passwordRequired(false), limit(-1)
{};

Channel::Channel(Channel const & ref)
{
    *this = ref;
    return ;
};

Channel & Channel::operator=(Channel const & ref)
{
    this->name = ref.name;
    this->guests = ref.guests;
    this->inviteOnly = ref.inviteOnly;
    this->limit = ref.limit;
    this->members = ref.members;
    this->operators = ref.operators;
    this->password = ref.password;
    this->passwordRequired = ref.passwordRequired;
    this->topic = ref.topic;
    this->topicRestriction = ref.topicRestriction;
    return *this;
};

bool Channel::operator==(Channel const & channel) const
{
    if (this->name == channel.name)
        return true;
    return false;
};

Channel::~Channel()
{};

bool Channel::findUser(Client const & user, std::vector<Client> const & tab) const
{
    std::vector<Client>::const_iterator it = std::find(tab.begin(), tab.end(), user);
    if (it == tab.end())
        return false;
    return true;
};

std::string const & Channel::getName(void) const
{
    return this->name;
};

std::string const & Channel::getTopic(void) const
{
    return this->topic;
};

bool Channel::setTopic(std::string const & topic)
{
    if (this->topic != topic)
    {
        this->topic = topic;
        return true;
    }
    return false;
};

std::vector<Client> const & Channel::getMembers(void) const
{
    return this->members;
};

bool Channel::addMember(Client const & user)
{
    if (findUser(user, this->members))
        return false;
    this->members.push_back(user);
    return true;
};

bool Channel::deleteMember(Client const & user)
{
    if (!findUser(user, this->members))
        return false;
    if (findUser(user, this->operators))
    {
        std::vector<Client>::iterator it = std::find(this->operators.begin(), this->operators.end(), user);
        this->operators.erase(it);
    }
    if (findUser(user, this->guests))
    {
        std::vector<Client>::iterator it = std::find(this->guests.begin(), this->guests.end(), user);
        this->guests.erase(it);
    }
    std::vector<Client>::iterator it = std::find(this->members.begin(), this->members.end(), user);
    this->members.erase(it);
    return true;
};

std::vector<Client> const & Channel::getOperators(void) const
{
    return this->operators;
};

std::vector<Client> const & Channel::getGuests(void) const
{
    return this->guests;
};

bool Channel::addGuest(Client const & user)
{
    if (findUser(user, this->guests))
        return false;
    this->guests.push_back(user);
    return true;
};


bool Channel::deleteGuest(Client const & user)
{
    if (!findUser(user, this->guests))
        return false;
    std::vector<Client>::iterator it = std::find(this->guests.begin(), this->guests.end(), user);
    this->guests.erase(it);
    return true;
};

bool Channel::getInviteOnly(void) const
{
    return this->inviteOnly;
};

bool Channel::setInviteOnly(void)
{
    if (this->inviteOnly)
        return false;
    this->inviteOnly = true;
    return true;
};

bool Channel::removeInviteOnly(void)
{
    if (!this->inviteOnly)
        return false;
    this->inviteOnly = false;
    return true;
};

bool Channel::getTopicRestriction(void) const
{
    return this->topicRestriction;
};

bool Channel::setTopicRestriction(void)
{
    if (this->topicRestriction)
        return false;
    this->topicRestriction = true;
    return true;
};

bool Channel::removeTopicRestriction(void)
{
    if (!this->topicRestriction)
        return false;
    this->topicRestriction = false;
    return true;
};

bool Channel::getPasswordRequired(void) const
{
    return this->passwordRequired;
};

bool Channel::setPasswordRequired(void)
{
    if (this->passwordRequired)
        return false;
    this->passwordRequired = true;
    return true;
};

bool Channel::removePasswordRequired(void)
{
    if (!this->passwordRequired)
        return false;
    this->passwordRequired = false;
    return true;
};

bool Channel::setPassword(std::string const & password)
{
    if (this->password == password)
        return false;
    this->password = password;
    return true;
};

bool Channel::comparePassword(std::string const & password)
{
    if (this->password == password)
        return true;
    return false;
};

bool Channel::getIsLimit(void) const
{
    if (this->limit == -1)
        return false;
    return true;
};
int Channel::getLimit(void) const
{
    return this->limit;
};
bool Channel::setLimit(int limit)
{
    if (this->limit == limit || limit < 1)
        return false;
    this->limit = limit;
    return true;
};

bool Channel::removeLimit(void)
{
    if (this->limit == -1)
        return false;
    this->limit = -1;
    return true;
};

bool Channel::giveOperatorStatus(Client const & user)
{
    if (this->findUser(user, this->operators))
        return false;
    this->operators.push_back(user);
    return true;
};

bool Channel::removeOperatorStatus(Client const & user)
{
    if (!findUser(user, this->operators))
        return false;
    std::vector<Client>::iterator it = std::find(this->operators.begin(), this->operators.end(), user);
    this->operators.erase(it);
    return true;
};