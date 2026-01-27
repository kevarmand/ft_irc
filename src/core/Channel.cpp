#include "./Channel.hpp"
#include "./Client.hpp"

#include <algorithm>


/*
** =========================
**  Helpers internes
** =========================
*/

static bool containsId(const std::vector<int64_t>& vec, int64_t id) {
	return std::find(vec.begin(), vec.end(), id) != vec.end();
}

static bool addUniqueId(std::vector<int64_t>& vec, int64_t id) {
	if (containsId(vec, id)) {
		return false;
	}
	vec.push_back(id);
	return true;
}

static bool removeId(std::vector<int64_t>& vec, int64_t id) {
	std::vector<int64_t>::iterator it = std::find(vec.begin(), vec.end(), id);
	if (it == vec.end()) {
		return false;
	}
	vec.erase(it);
	return true;
}

/*
** =========================
**  Constructors / Destructor / Assignment
** =========================
*/

Channel::Channel(const std::string& name)
	: _name(name),
	  _topic(""),
	  _inviteOnly(false),
	  _topicRestriction(false),
	  _passwordRequired(false),
	  _password(""),
	  _limit(-1) {
}

Channel::Channel(Channel const & ref)
	: _name(ref._name),
	  _topic(ref._topic),
	  _members(ref._members),
	  _operators(ref._operators),
	  _guests(ref._guests),
	  _inviteOnly(ref._inviteOnly),
	  _topicRestriction(ref._topicRestriction),
	  _passwordRequired(ref._passwordRequired),
	  _password(ref._password),
	  _limit(ref._limit) {
}

Channel & Channel::operator=(Channel const & ref) {
	if (this != &ref) {
		this->_name = ref._name;
		this->_topic = ref._topic;
		this->_members = ref._members;
		this->_operators = ref._operators;
		this->_guests = ref._guests;
		this->_inviteOnly = ref._inviteOnly;
		this->_topicRestriction = ref._topicRestriction;
		this->_passwordRequired = ref._passwordRequired;
		this->_password = ref._password;
		this->_limit = ref._limit;
	}
	return *this;
}

Channel::~Channel() {
}

/*
** =========================
**  Basic getters / setters
** =========================
*/

const std::string& Channel::getName() const {
	return this->_name;
}

const std::string& Channel::getTopic() const {
	return this->_topic;
}

bool Channel::setTopic(const std::string& topic) {
	if (this->_topic == topic) {
		return false;
	}
	this->_topic = topic;
	return true;
}

/*
** =========================
**  IDs accessors
** =========================
*/

const std::vector<int64_t>& Channel::getMemberIds() const {
	return this->_members;
}

const std::vector<int64_t>& Channel::getOperatorIds() const {
	return this->_operators;
}

const std::vector<int64_t>& Channel::getGuestIds() const {
	return this->_guests;
}

bool Channel::isRemovable() const {
	return (this->_members.empty() || (this->_members.size() == 1 && this->_members[0] == 0));
}

/*
** =========================
**  Members management (IDs)
** =========================
*/

bool Channel::addMemberId(int64_t clientId) {
	if (!addUniqueId(this->_members, clientId)) {
		return false;
	}
	removeId(this->_guests, clientId);
	return true;
}

bool Channel::removeMemberId(int64_t clientId) {
	if (!removeId(this->_members, clientId)) {
		return false;
	}
	removeId(this->_operators, clientId);
	removeId(this->_guests, clientId);
	return true;
}

bool Channel::isMemberId(int64_t clientId) const {
	return containsId(this->_members, clientId);
}

/*
** =========================
**  Guests management (IDs)
** =========================
*/

bool Channel::addGuestId(int64_t clientId) {
	return addUniqueId(this->_guests, clientId);
}

bool Channel::removeGuestId(int64_t clientId) {
	return removeId(this->_guests, clientId);
}

bool Channel::isGuestId(int64_t clientId) const {
	return containsId(this->_guests, clientId);
}

/*
** =========================
**  Operators management (IDs)
** =========================
*/

bool Channel::addOperatorId(int64_t clientId) {
	if (!isMemberId(clientId)) {
		return false;
	}
	return addUniqueId(this->_operators, clientId);
}

bool Channel::removeOperatorId(int64_t clientId) {
	return removeId(this->_operators, clientId);
}

bool Channel::isOperatorId(int64_t clientId) const {
	return containsId(this->_operators, clientId);
}

/*
** =========================
**  Convenience wrappers (Client)
** =========================
*/

bool Channel::addMember(const Client& user) {
	return addMemberId(user.getClientId());
}

bool Channel::removeMember(const Client& user) {
	return removeMemberId(user.getClientId());
}

bool Channel::addGuest(const Client& user) {
	return addGuestId(user.getClientId());
}

bool Channel::removeGuest(const Client& user) {
	return removeGuestId(user.getClientId());
}

bool Channel::giveOperatorStatus(const Client& user) {
	return addOperatorId(user.getClientId());
}

bool Channel::removeOperatorStatus(const Client& user) {
	return removeOperatorId(user.getClientId());
}

bool Channel::isMember(const Client& user) const {
	return isMemberId(user.getClientId());
}

bool Channel::isOperator(const Client& user) const {
	return isOperatorId(user.getClientId());
}

bool Channel::isGuest(const Client& user) const {
	return isGuestId(user.getClientId());
}

const std::string& Channel::getPassword(void) const {
	return this->_password;
}


/*
** =========================
**  Channel modes / flags
** =========================
*/

bool Channel::getInviteOnly() const {
	return this->_inviteOnly;
}

void Channel::setInviteOnly() {
	this->_inviteOnly = true;
}

void Channel::removeInviteOnly() {
	this->_inviteOnly = false;
}

bool Channel::getTopicRestriction() const {
	return this->_topicRestriction;
}

void Channel::setTopicRestriction() {
	this->_topicRestriction = true;
}

void Channel::removeTopicRestriction() {
	this->_topicRestriction = false;
}

bool Channel::getPasswordRequired() const {
	return this->_passwordRequired;
}

void Channel::setPasswordRequired() {
	this->_passwordRequired = true;
}

void Channel::removePasswordRequired() {
	this->_passwordRequired = false;
}

void Channel::setPassword(const std::string& password) {
	this->_password = password;
}

bool Channel::comparePassword(const std::string& password) const {
	return this->_password == password;
}

bool Channel::getIsLimit() const {
	return this->_limit != -1;
}

int Channel::getLimit() const {
	return this->_limit;
}

bool Channel::setLimit(int limit) {
	if (limit < 1 || this->_limit == limit) {
		return false;
	}
	this->_limit = limit;
	return true;
}

void Channel::removeLimit() {
	this->_limit = -1;
}

bool Channel::isFull() const {
	if (!this->getIsLimit()) {
		return false;
	}
	return this->_members.size() >= static_cast<size_t>(this->_limit);
}

