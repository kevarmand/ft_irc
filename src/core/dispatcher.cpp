#include "dispatcher.hpp"   // declares: s_command, e_cmd_status, dispatchOneCommand(...)
#include "ircReplies.hpp"   // irc::errUnknownCommand / irc::errNotRegistered
#include "Client.hpp"       // class Client
#include "Channel.hpp"      // class Channel
#include "Server.hpp"       // class Server
#include <cctype>           // std::toupper
#include <string>
#include <vector>

namespace
{
	static std::string toUpperCopy(const std::string &s) {
		std::string out;
		out.reserve(s.size());
		for (size_t i = 0; i < s.size(); ++i) {
			const unsigned char c = static_cast<unsigned char>(s[i]);
			out.push_back(static_cast<char>(std::toupper(c)));
		}
		return out;
	}
}

e_cmd_status Server::dispatchOneCommand(Client &client, const std::vector<std::string> &args) {
	struct s_command {
		const char *name;
		e_cmd_status (Server::*handler)(Client &, const std::vector<std::string> &);
		bool preAuthAllowed;
	};

	static const s_command g_commandTable[] =
	{
		{ "PASS",	&Server::handlePass,	true  },
		{ "NICK",	&Server::handleNick,	true  },
		{ "USER",	&Server::handleUser,	true  },
		{ "QUIT",	&Server::handleQuit,	true  },
		{ "JOIN",	&Server::handleJoin,	false },
		{ "PRIVMSG",&Server::handlePrivmsg,	false },
		{ "KICK",	&Server::handleKick,	false },
		{ "PING",	&Server::handlePing,	true  },
		{ "CAP",	&Server::handleCap,		true  },
		{ "INVITE",	&Server::handleInvite,	false },
		{ "TOPIC",	&Server::handleTopic,	false },
		{ "MODE",	&Server::handleMode,	false },
		{ "PART",	&Server::handlePart,	false },
		{ 0,		0,						false }
	};

	if (args.empty() || args[0].empty())
		return CMD_OK;

	const std::string cmdUpper = toUpperCopy(args[0]);
	const s_command *entry = 0;
	for (size_t i = 0; g_commandTable[i].name; ++i) {
		if (cmdUpper == g_commandTable[i].name) {
			entry = &g_commandTable[i];
			break;
		}
	}
	if (!entry || !entry->handler) {
		irc::errUnknownCommand(client, args[0]);
		return CMD_OK;
	}
	if (!client.getRegisteredStatus() && !entry->preAuthAllowed) {
		irc::errNotRegistered(client);
		return CMD_OK;
	}
	return (this->*entry->handler)(client, args);
}