#include "Client.hpp"

#include <cstddef>
#include <cstring>

/*
** =========================
**  Constructors / Destructor /Assignment
** =========================
*/

Client::Client(int socket, int64_t clientId)
	: _clientId(clientId),
	  _socket(socket),
	  _username(""),
	  _nickname(""),
	  _authenticated(false),
	  _registered(false),
	  _capNegotiationDone(true),
	  _inBuffer(""),
	  _outBuffer(""),
	  _isBot(false),
	  _toDelete(false) {
}

Client::Client(int socket, int64_t clientId, bool isBot)
	: _clientId(clientId),
	  _socket(socket),
	  _username(""),
	  _nickname(""),
	  _authenticated(true),
	  _registered(true),
	  _capNegotiationDone(true),
	  _inBuffer(""),
	  _outBuffer(""),
	  _isBot(isBot),
	  _toDelete(false) {
}


Client::Client(Client const & ref)
	: _clientId(ref._clientId),
	  _socket(ref._socket),
	  _username(ref._username),
	  _nickname(ref._nickname),
	  _authenticated(ref._authenticated),
	  _registered(ref._registered),
	  _capNegotiationDone(ref._capNegotiationDone),
	  _inBuffer(ref._inBuffer),
	  _outBuffer(ref._outBuffer),
	  _isBot(ref._isBot),
	  _toDelete(ref._toDelete) {
}

Client & Client::operator=(Client const & ref) {
	if (this != &ref) {
		this->_clientId = ref._clientId;
		this->_socket = ref._socket;
		this->_username = ref._username;
		this->_nickname = ref._nickname;
		this->_authenticated = ref._authenticated;
		this->_registered = ref._registered;
		this->_capNegotiationDone = ref._capNegotiationDone;
		this->_inBuffer = ref._inBuffer;
		this->_outBuffer = ref._outBuffer;
		this->_isBot = ref._isBot;
		this->_toDelete = ref._toDelete;
	}
	return *this;
}

Client::~Client() {
	// close socket ici si besoin, mais en general c'est le Server qui gere la policy
}

/*
** =========================
**  Identity / Basic getters / setters
** =========================
*/

bool Client::operator==(Client const & user) const {
	return this->_clientId == user._clientId;
}

int64_t Client::getClientId() const {
	return this->_clientId;
}

int Client::getSocket() const {
	return this->_socket;
}

const std::string& Client::getUsername() const {
	return this->_username;
}

bool Client::setUsername(const std::string& username) {
	if (!this->_username.empty()) {
		return false;
	}
	this->_username = username;
	return true;
}

const std::string& Client::getNickname() const {
	return this->_nickname;
}

void Client::setNickname(const std::string& nickname) {
	this->_nickname = nickname;
}


/*
** =========================
**  Auth / Register / CAP
** =========================
*/

bool Client::getAuthenticatedStatus() const {
	return this->_authenticated;
}

void Client::setAuthenticated() {
	this->_authenticated = true;
}

bool Client::getRegisteredStatus() const {
	return this->_registered;
}

bool Client::tryRegisterIfReady() {
	if (getAuthenticatedStatus()
		&& !getNickname().empty()
		&& !getUsername().empty()
		&& isCapNegotiationDone()
		&& !getRegisteredStatus()) {
		setRegistered();
		return true;
	}
	return false;
}

bool Client::setRegistered() {
	this->_registered = true;
	return true;
}

bool Client::isCapNegotiationDone(void) const {
	return this->_capNegotiationDone;
}

void Client::beginCapNegotiation(void) {
	this->_capNegotiationDone = false;
}

void Client::endCapNegotiation(void) {
	this->_capNegotiationDone = true;
}

Client::State Client::getStatus() const {
	if (this->_registered) {
		return Client::STATE_REGISTERED;
	}
	if (this->_authenticated) {
		return Client::STATE_AUTH;
	}
	return Client::STATE_NEW;
}

/*
** =========================
**  OUT buffer helpers
** =========================
*/

bool Client::hasPendingOutput() const {
	return !this->_outBuffer.empty();
}

size_t Client::outSize() const {
	return this->_outBuffer.size();
}

void Client::queueOut(const std::string& data) {
	this->_outBuffer += data;
}

void Client::queueOutLine(const std::string& msg) {
	this->_outBuffer += (msg + "\r\n");
}

std::string Client::peekOut(size_t maxBytes) const {
	if (maxBytes >= this->_outBuffer.size()) {
		return this->_outBuffer;
	}
	return this->_outBuffer.substr(0, maxBytes);
}

void Client::consumeOut(size_t n) {
	if (n >= this->_outBuffer.size()) {
		this->_outBuffer.clear();
		return;
	}
	this->_outBuffer.erase(0, n);
}

/*
** =========================
**  IN buffer helpers
** =========================
*/

void Client::appendIn(const char* data, size_t n) {
	if (!data || n == 0) {
		return;
	}
	this->_inBuffer.append(data, n);
}

bool Client::hasLine() const {
	return this->_inBuffer.find('\n') != std::string::npos;
}

void Client::queueInLine(const std::string& msg) {
	this->_inBuffer += (msg + "\r\n");
}

std::string Client::popLine() {
	size_t pos = this->_inBuffer.find('\n');
	if (pos == std::string::npos) {
		return "";
	}

	std::string line = this->_inBuffer.substr(0, pos);
	this->_inBuffer.erase(0, pos + 1);

	if (!line.empty() && line[line.size() - 1] == '\r') {
		line.erase(line.size() - 1);
	}
	return line;
}

std::string Client::getBufferIn() const {
	return this->_inBuffer;
}

/*
** =========================
**  Bot
** =========================
*/

bool Client::isBot() const {
	return this->_isBot;
}

/*
** =========================
**  To delete flag
** =========================
*/

bool Client::isToDelete() const {
	return this->_toDelete;
}

void Client::markToDelete() {
	this->_toDelete = true;
}