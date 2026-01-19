/* =========================
   FILE: src/bot/Bot.hpp
   ========================= */

#ifndef BOT_HPP
#define BOT_HPP

#include <string>
#include <vector>
#include <stdint.h>

class Server;
class Client;

class Bot
{
	public:
		Bot();
		~Bot();

		void		bind(Server& server, int64_t botId);
		void		tick();

	private:
		Server*		_server;
		int64_t		_botId;

	private:
		Client*		botClient();

		void		handleLine(const std::string& line);
		void		handleInvite(const std::string& fromNick,
						const std::string& targetNick,
						const std::string& channel);
		void		handlePrivmsg(const std::string& fromNick,
						const std::string& target,
						const std::string& text);
};

#endif