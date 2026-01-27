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
#include <cstdlib>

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

/* =========================
   Helpers (parsing / match)
   ========================= */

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

static size_t skipSpaces(const std::string& s)
{
	size_t i;

	i = 0;
	while (i < s.size() && std::isspace((unsigned char)s[i]))
		++i;
	return i;
}

static bool startsWithBangCmd(const std::string& text, const std::string& cmd)
{
	size_t i;
	size_t j;

	i = skipSpaces(text);
	if (i + cmd.size() > text.size())
		return false;
	j = 0;
	while (j < cmd.size())
	{
		if (text[i + j] != cmd[j])
			return false;
		++j;
	}
	if (i + cmd.size() == text.size())
		return true;
	return std::isspace((unsigned char)text[i + cmd.size()]);
}

static bool containsCaseInsensitive(const std::string& haystack, const std::string& needle)
{
	size_t i;
	size_t j;

	if (needle.empty())
		return true;
	if (haystack.size() < needle.size())
		return false;

	i = 0;
	while (i + needle.size() <= haystack.size())
	{
		j = 0;
		while (j < needle.size())
		{
			unsigned char a = (unsigned char)haystack[i + j];
			unsigned char b = (unsigned char)needle[j];
			if ((char)std::tolower(a) != (char)std::tolower(b))
				break;
			++j;
		}
		if (j == needle.size())
			return true;
		++i;
	}
	return false;
}

static size_t randIndex(size_t n)
{
	static bool seeded = false;

	if (!seeded)
	{
		std::srand((unsigned int)std::time(NULL));
		seeded = true;
	}
	if (n == 0)
		return 0;
	return (size_t)(std::rand() % (int)n);
}

static Client* pickRandomChannelMember(Server& server, const Channel& chan, int64_t excludeId)
{
	const std::vector<int64_t>& ids = chan.getMemberIds();
	std::vector<int64_t> candidates;
	size_t i;

	i = 0;
	while (i < ids.size())
	{
		if (ids[i] != excludeId)
			candidates.push_back(ids[i]);
		++i;
	}
	if (candidates.empty())
		return NULL;
	return server.findClientById(candidates[randIndex(candidates.size())]);
}

/* =========================
   Bot loop
   ========================= */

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

void Bot::handlePrivmsg(const std::string& fromNick, const std::string& target, const std::string& text)
{
	Client* bot;
	Client* from;
	Channel* chan;

	bot = botClient();
	if (!bot || !_server)
		return;
	if (fromNick.empty())
		return;

	from = _server->findClientByNickname(fromNick);
	if (!from)
		return;

	if (!isChannelName(target))
		return;

	chan = _server->findChannelByName(target);
	if (!chan)
		return;

	if (startsWithBangCmd(text, "!time"))
	{
		irc::msgPrivmsgToUser(*bot, *from, localTimeString());
		return;
	}
	if (startsWithBangCmd(text, "!help"))
	{
		irc::msgPrivmsgToUser(*bot, *from, "Commands: !help !time !expelliarmus !avadaKedavra !wingardiumLeviosa");
		return;
	}
	if (startsWithBangCmd(text, "!wingardiumLeviosa"))
	{
		irc::msgPrivmsgToUser(*bot, *from, "It's LEVIOSAAAAAAAA");
		return;
	}
	if (startsWithBangCmd(text, "!expelliarmus"))
	{
		Client* victim = pickRandomChannelMember(*_server, *chan, bot->getClientId());
		if (!victim)
			return;
		_server->broadcastKick(*chan, *bot, victim->getNickname(), "Expelliarmus!");
		chan->removeMember(*victim);
		if (chan->isRemovable())
			_server->removeChannel(chan);
		return;
	}
	if (startsWithBangCmd(text, "!avadaKedavra"))
	{
		Client* victim = pickRandomChannelMember(*_server, *chan, bot->getClientId());
		if (!victim)
			return;

		irc::msgPrivmsgToUser(*bot, *from, "Avada Kedavra.");
		_server->dropClient(*victim, "Avada Kedavra");
		return;
	}
	if (containsCaseInsensitive(text, "voldemort"))
	{
		irc::msgPrivmsgToUser(*bot, *from, "Celui dont on ne doit pas prononcer le nom.");
		_server->broadcastKick(*chan, *bot, from->getNickname(),
			"He Who Must Not Be Named");
		chan->removeMember(*from);
		if (chan->isRemovable())
			_server->removeChannel(chan);
		return;
	}
}
