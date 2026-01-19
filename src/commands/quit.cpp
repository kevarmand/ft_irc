#include "dispatcher.hpp"
#include "Client.hpp"
#include "Channel.hpp"
#include "Server.hpp"
#include "ircReplies.hpp"

#include <string>
#include <vector>

static std::string quitReasonOrDefault(const std::vector<std::string>& args) {
	if (args.size() < 2 || args[1].empty())
		return "Client disconnected";
	return args[1];
}

e_cmd_status	Server::handleQuit(Client &client, const std::vector<std::string> &args) {
	const std::string reason = quitReasonOrDefault(args);
	broadcastQuitShared(client, reason);
	return CMD_DROP_CLIENT;
}
