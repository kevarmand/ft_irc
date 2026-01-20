/* =========================
   FILE: src/bot/Bot.cpp
   ========================= */

#include "Bot.hpp"
#include "Server.hpp"
#include "Client.hpp"
#include "Channel.hpp"
#include "ircReplies.hpp"
#include "protocolHelper.hpp"

#include <ctime>
#include <cctype>
#include <vector>

Bot::Bot() : _server(NULL), _botId(0)
{
}

Bot::~Bot()
{
}

void Bot::bind(Server& server, int64_t botId)
{
	_server = &server;
	_botId = botId;
}

Client* Bot::botClient()
{
	if (!_server)
		return NULL;
	return _server->findClientById(_botId);
}

static std::string extractNickFromPrefix(const std::string& prefix)
{
	size_t start;
	size_t end;

	if (prefix.empty())
		return "";
	start = 0;
	if (prefix[0] == ':')
		start = 1;
	end = prefix.find('!', start);
	if (end == std::string::npos)
		end = prefix.find('@', start);
	if (end == std::string::npos)
		end = prefix.find(' ', start);
	if (end == std::string::npos)
		end = prefix.size();
	if (end <= start)
		return "";
	return prefix.substr(start, end - start);
}

static std::string prefixNickFromLine(const std::string& line)
{
	size_t space;

	if (line.empty() || line[0] != ':')
		return "";
	space = line.find(' ');
	if (space == std::string::npos)
		return "";
	return extractNickFromPrefix(line.substr(0, space));
}

static bool isChannelName(const std::string& target)
{
	if (target.empty())
		return false;
	return (target[0] == '#' || target[0] == '&');
}

static std::string localTimeString()
{
	std::time_t now;
	std::tm* t;
	char buf[64];

	now = std::time(NULL);
	t = std::localtime(&now);
	if (!t)
		return "time unavailable";
	std::strftime(buf, sizeof(buf), "%H:%M:%S", t);
	return std::string(buf);
}

void Bot::tick()
{
	Client* bot;

	bot = botClient();
	if (!bot)
		return;

	while (bot->hasLine())
		handleLine(bot->popLine());
}

void Bot::handleLine(const std::string& line)
{
	Client* bot;
	std::vector<std::string> args;
	std::string fromNick;

	bot = botClient();
	if (!bot || !_server)
		return;

	if (line.empty())
		return;

	fromNick = prefixNickFromLine(line);
	if (!fromNick.empty() && fromNick == bot->getNickname())
		return;

	args = parseCommand(line);
	if (args.empty())
		return;

	if (args[0] == "INVITE")
	{
		if (args.size() < 3)
			return;
		handleInvite(fromNick, args[1], args[2]);
		return;
	}
	if (args[0] == "PRIVMSG")
	{
		if (args.size() < 3)
			return;
		handlePrivmsg(fromNick, args[1], args[2]);
		return;
	}
}

void Bot::handleInvite(const std::string& fromNick, const std::string& targetNick, const std::string& channel)
{
	Client* bot;
	Channel* chan;

	(void)fromNick;

	bot = botClient();
	if (!bot || !_server)
		return;
	if (targetNick != bot->getNickname())
		return;
	if (channel.empty())
		return;

	chan = _server->findChannelByName(channel);
	if (!chan)
		return;

	if (!chan->isMember(*bot))
	{
		chan->addMember(*bot);
		_server->broadcastJoin(*chan, *bot);
	}
}


void Bot::handlePrivmsg(const std::string& fromNick, const std::string& target, const std::string& text) {
	Client* bot;
	Client* from;

	bot = botClient();
	if (!bot || !_server)
		return;
	if (fromNick.empty())
		return;
	from = _server->findClientByNickname(fromNick);
	//check si target est bien un channel 
	if (!isChannelName(target))
		return;
	if (!from)
		return;

	if (text.find("!time") != std::string::npos) {
		irc::msgPrivmsgToUser(*bot, *from, localTimeString());
		return;
	}
	if (text.find("!help") != std::string::npos)
	{
		irc::msgPrivmsgToUser(*bot, *from, "Commands: !help !time");
		return;
	}
}