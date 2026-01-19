#ifndef CLIENT_H
#define CLIENT_H

#include <string>
#include <stdint.h>

class Client
{
	public:
		enum State
		{
			STATE_NEW,
			STATE_AUTH,
			STATE_REGISTERED
		};
		Client(int socket, int64_t clientId);
		Client(int socket, int64_t clientId, bool isBot);
		Client(Client const & ref);
		Client & operator=(Client const & ref);
		~Client();

		bool					operator==(Client const & user) const;

		int64_t					getClientId() const;
		int						getSocket() const;

		const std::string&		getUsername() const;
		bool					setUsername(const std::string& username);

		const std::string&		getNickname() const;
		void					setNickname(const std::string& nickname);

		bool					getAuthenticatedStatus() const;
		void					setAuthenticated();

		bool					getRegisteredStatus() const;
		bool					tryRegisterIfReady();
		bool					setRegistered();

		bool 					isCapNegotiationDone(void) const;
		void 					beginCapNegotiation(void);
		void 					endCapNegotiation(void);

		State					getStatus() const;

		// ===== OUT buffer =====
		bool					hasPendingOutput() const;
		size_t					outSize() const;
		void					queueOut(const std::string& data);
		void					queueOutLine(const std::string& msg);
		std::string				peekOut(size_t maxBytes) const;
		void					consumeOut(size_t n);

		// ===== IN buffer =====
		void					appendIn(const char* data, size_t n);
		void					queueInLine(const std::string& msg);
		bool					hasLine() const;
		std::string				popLine();
		std::string				getBufferIn() const;

		//Bot
		bool					isBot() const;

		bool					idToDelete() const;
		void					markToDelete();

	private:
		Client();

	private:
		int64_t					_clientId;
		int						_socket;

		std::string				_username;
		std::string				_nickname;

		bool					_authenticated;
		bool					_registered;
		bool					_capNegotiationDone;

		std::string				_inBuffer;
		std::string				_outBuffer;

		//Bot
		bool					_isBot;

		bool					_toDelete;
};

#endif
// Le buffer permet de reconstituer des commandes IRC complètes à partir d’un flux TCP qui peut être fragmenté ou regroupé arbitrairement