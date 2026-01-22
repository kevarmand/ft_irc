/* ===== src/commands/ping.cpp ===== */

#include "Server.hpp"
#include "Client.hpp"
#include "ircReplies.hpp"
#include <string>
#include <vector>

e_cmd_status	Server::handlePing(Client &client, const std::vector<std::string> &args)
{
	if (args.size() < 2 || args[1].empty())
	{
		irc::errNoOrigin(client);
		return CMD_OK;
	}
	if (args.size() >= 3 || args[2] != irc::serverName())
	{
		irc::errNoSuchServer(client, args[2]);
		return CMD_OK;
	}
	irc::msgPong(client, args[1]);
	return CMD_OK;
}
