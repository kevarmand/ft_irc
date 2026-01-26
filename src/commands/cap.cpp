#include "dispatcher.hpp"
#include "ircReplies.hpp"
#include "Client.hpp"
#include "Server.hpp"
#include "log.hpp"

static std::string joinCapsFromArgs(const std::vector<std::string>& args)
{
	// args = ["CAP", "REQ", <cap1>, <cap2>, ...]
	// on reconstruit "cap1 cap2 ..." (sans ':', car ton parsing l'enlève)
	std::string reqCaps;
	size_t i = 2;

	while (i < args.size())
	{
		if (!reqCaps.empty())
			reqCaps += " ";
		reqCaps += args[i];
		++i;
	}
	return reqCaps;
}

e_cmd_status	Server::handleCap(Client &client, const std::vector<std::string> &args)
{
	if (args.size() < 2)
		return CMD_OK;

	if (args[1] == "LS") {
		irc::msgCapLs(client, "");
		if (!client.getRegisteredStatus())
			client.beginCapNegotiation();
		return CMD_OK;
	}

	if (args[1] == "REQ" && args.size() > 2) {
		const std::string reqCaps = joinCapsFromArgs(args);
		irc::msgCapNak(client, reqCaps);
		return CMD_OK;
	}

	if (args[1] == "END") {
		if (!client.getRegisteredStatus()) {
			client.endCapNegotiation();
			if (client.tryRegisterIfReady()) {
				log::stateRegistered(client);
				irc::rplWelcome(client);
			}
		}
		return CMD_OK;
	}
	return CMD_OK;
}
