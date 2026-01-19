#include "log.hpp"
#include "Client.hpp"
#include <ctime>
#include <cstdio>
#include <sstream>
#include <iostream>

namespace log
{
	static bool         g_enabled = true;
	static bool         g_colors = true;
	static int          g_flags = LOG_NONE;
	static std::string  g_serverName = "OhYeahServer";
	static int          g_snapshotInterval = 30;
	static std::time_t  g_lastSnapshot = 0;

	static const char* cReset(void)      { return g_colors ? "\033[0m" : ""; }
	// static const char* cBold(void)       { return g_colors ? "\033[1m" : ""; }
	static const char* cDim(void)        { return g_colors ? "\033[2m" : ""; }
	static const char* cWhite(void)      { return g_colors ? "\033[37m" : ""; }
	static const char* cGray(void)       { return g_colors ? "\033[90m" : ""; }
	static const char* cBlueBold(void)   { return g_colors ? "\033[1;34m" : ""; }
	static const char* cOrangeBold(void) { return g_colors ? "\033[1;33m" : ""; }
	static const char* cRed(void)        { return g_colors ? "\033[31m" : ""; }
	static const char* cOrange(void)     { return g_colors ? "\033[33m" : ""; }
	static const char* cGreen(void)      { return g_colors ? "\033[32m" : ""; }

	static void printLine(const std::string& s) { std::cout << s << std::endl; }

	static std::string nowTimeMs(void)
	{
		std::time_t t = std::time(NULL);
		std::tm* tm = std::localtime(&t);
		long ms = 0;
		ms = (long)((std::clock() * 1000.0) / (double)CLOCKS_PER_SEC) % 1000;

		char buf[64];
		std::sprintf(buf, "%02d:%02d:%02d.%03ld",
			tm->tm_hour, tm->tm_min, tm->tm_sec, ms);
		return std::string(buf);
	}

	static std::string padOrTrim(const std::string& s, size_t w)
	{
		if (s.size() == w)
			return s;
		if (s.size() > w)
			return s.substr(0, w);
		return s + std::string(w - s.size(), ' ');
	}

	static const char* statusText(Client::State st)
	{
		if (st == Client::STATE_NEW)
			return "NEW";
		if (st == Client::STATE_AUTH)
			return "AUTH";
		return "REG";
	}

	static const char* statusColor(Client::State st)
	{
		if (!g_colors)
			return "";
		if (st == Client::STATE_NEW)
			return cRed();
		if (st == Client::STATE_AUTH)
			return cOrange();
		return cGreen();
	}

	static std::string fmtIdent(int fd, const std::string& nick, Client::State st)
	{
		std::ostringstream oss;

		oss << "[fd=";
		if (fd < 0)
			oss << " ???";
		else
		{
			if (fd < 10) oss << "   " << fd;
			else if (fd < 100) oss << "  " << fd;
			else if (fd < 1000) oss << " " << fd;
			else oss << fd;
		}
		oss << " ";

		std::string nn = nick.empty() ? "*" : nick;
		oss << "nick=" << padOrTrim(nn, 9) << " ";

		if (g_colors) oss << statusColor(st);
		oss << statusText(st);
		if (g_colors) oss << cReset();

		oss << "]";
		return oss.str();
	}

	static bool isErrorNumericLine(const std::string& raw)
	{
		size_t i = 0;

		while (i < raw.size() && (raw[i] == ' ' || raw[i] == '\t'))
			++i;

		if (i < raw.size() && raw[i] == ':')
		{
			while (i < raw.size() && raw[i] != ' ')
				++i;
			while (i < raw.size() && raw[i] == ' ')
				++i;
		}

		if (i + 2 >= raw.size())
			return false;
		if (raw[i] < '0' || raw[i] > '9') return false;
		if (raw[i + 1] < '0' || raw[i + 1] > '9') return false;
		if (raw[i + 2] < '0' || raw[i + 2] > '9') return false;
		return (raw[i] == '4' || raw[i] == '5');
	}

	void init(int flags, bool colors)
	{
		g_flags = flags;
		g_colors = colors;
		g_enabled = true;
		g_lastSnapshot = 0;
	}

	void setFlags(int flags) { g_flags = flags; }
	int flags(void) { return g_flags; }

	void setEnabled(bool enabled) { g_enabled = enabled; }
	bool enabled(void) { return g_enabled; }

	void setColors(bool enabled) { g_colors = enabled; }
	bool colors(void) { return g_colors; }

	void setServerName(const std::string& name)
	{
		if (!name.empty())
			g_serverName = name;
	}

	const std::string& serverName(void) { return g_serverName; }

	void setSnapshotIntervalSeconds(int seconds)
	{
		if (seconds < 1)
			seconds = 1;
		g_snapshotInterval = seconds;
	}

	int snapshotIntervalSeconds(void) { return g_snapshotInterval; }

	std::string visibleLine(const std::string& raw)
	{
		std::ostringstream oss;

		for (size_t i = 0; i < raw.size(); ++i)
		{
			unsigned char c = static_cast<unsigned char>(raw[i]);

			if (c == '\r')
				oss << "\\r";
			else if (c == '\n')
				oss << "\\n";
			else if (c < 32 || c == 127)
			{
				char buf[8];
				std::sprintf(buf, "\\x%02X", (unsigned int)c);
				oss << buf;
			}
			else
				oss << raw[i];
		}
		return oss.str();
	}

	std::string visibleBuf(const char* buf, int len)
	{
		if (!buf || len <= 0)
			return "";
		return visibleLine(std::string(buf, (size_t)len));
	}

	void sockOpen(int fd, const std::string& ipPort)
	{
		if (!log::g_enabled)
			return;

		std::ostringstream oss;
		oss << "[" + nowTimeMs() + "] ";
		if (g_colors) oss << cGray();
		oss << "SOCK + ";
		oss << "fd=" << fd;
		if (!ipPort.empty())
			oss << " ip=" << ipPort;
		if (g_colors) oss << cReset();
		printLine(oss.str());
	}

	void sockClose(int fd, const std::string& reason)
	{
		if (!g_enabled)
			return;

		std::ostringstream oss;
		oss << "[" + nowTimeMs() + "] ";
		if (g_colors) oss << cGray();
		oss << "SOCK - ";
		oss << "fd=" << fd;
		if (!reason.empty())
			oss << " reason=" << reason;
		if (g_colors) oss << cReset();
		printLine(oss.str());
	}

	void clientAccepted(const Client& client, const std::string& ipPort)
	{
		if (!g_enabled)
			return;

		std::ostringstream oss;
		oss << "[" + nowTimeMs() + "] ";
		if (g_colors) oss << cGray();
		oss << "CLIENT + ";
		oss << fmtIdent(client.getSocket(), client.getNickname(), client.getStatus());
		if (!ipPort.empty())
			oss << " ip=" << ipPort;
		if (g_colors) oss << cReset();
		printLine(oss.str());
	}

	void clientRemoved(const Client& client, const std::string& reason)
	{
		if (!g_enabled)
			return;

		std::ostringstream oss;
		oss << "[" + nowTimeMs() + "] ";
		if (g_colors) oss << cGray();
		oss << "CLIENT - ";
		oss << fmtIdent(client.getSocket(), client.getNickname(), client.getStatus());
		if (!reason.empty())
			oss << " reason=" << reason;
		if (g_colors) oss << cReset();
		printLine(oss.str());
	}

	void channelCreated(const std::string& chanName)
	{
		if (!g_enabled)
			return;

		std::ostringstream oss;
		oss << "[" + nowTimeMs() + "] ";
		if (g_colors) oss << cGray();
		oss << "CHAN + ";
		oss << chanName;
		if (g_colors) oss << cReset();
		printLine(oss.str());
	}

	void channelDestroyed(const std::string& chanName)
	{
		if (!g_enabled)
			return;

		std::ostringstream oss;
		oss << "[" + nowTimeMs() + "] ";
		if (g_colors) oss << cGray();
		oss << "CHAN - ";
		oss << chanName;
		if (g_colors) oss << cReset();
		printLine(oss.str());
	}

	void in(const Client& client, const std::string& line)
	{
		if (!g_enabled || !(g_flags & LOG_HUMAN))
			return;

		printLine("");

		std::ostringstream oss;
		oss << "[" + nowTimeMs() + "]\t";

		if (g_colors) oss << cBlueBold();
		oss << "=> IN ";
		if (g_colors) oss << cReset();

		oss << fmtIdent(client.getSocket(), client.getNickname(), client.getStatus()) << " ";

		if (g_colors) oss << cWhite();
		oss << visibleLine(line);
		if (g_colors) oss << cReset();

		printLine(oss.str());
	}

	void out(const Client& client, const std::string& line)
	{
		if (!g_enabled || !(g_flags & LOG_HUMAN))
			return;

		const bool isErr = isErrorNumericLine(line);

		std::ostringstream oss;
		oss << "[" + nowTimeMs() + "]\t\t";

		if (g_colors) oss << cOrangeBold();
		oss << "<= OUT";
		if (g_colors) oss << cReset();

		if (isErr)
		{
			oss << " ";
			if (g_colors) oss << cRed();
			oss << "ERR";
			if (g_colors) oss << cReset();
		}

		oss << " ";
		oss << fmtIdent(client.getSocket(), client.getNickname(), client.getStatus()) << " ";

		if (g_colors) oss << cWhite();
		oss << visibleLine(line);
		if (g_colors) oss << cReset();

		printLine(oss.str());
	}

	void recvChunk(const Client& client, const char* buf, int len)
	{
		if (!g_enabled || !(g_flags & LOG_NETWORK))
			return;

		std::ostringstream oss;
		oss << "[" + nowTimeMs() + "]\t";
		if (g_colors) oss << cGray();
		oss << "RECV ";
		if (g_colors) oss << cReset();

		oss << fmtIdent(client.getSocket(), client.getNickname(), client.getStatus());
		oss << " bytes=" << len << " ";

		if (g_colors) oss << cWhite();
		oss << visibleBuf(buf, len);
		if (g_colors) oss << cReset();

		printLine(oss.str());
	}

	void sendChunk(const Client& client, const char* buf, int len)
	{
		if (!g_enabled || !(g_flags & LOG_NETWORK))
			return;

		std::ostringstream oss;
		oss << "[" + nowTimeMs() + "]\t";
		if (g_colors) oss << cGray();
		oss << "SEND ";
		if (g_colors) oss << cReset();

		oss << fmtIdent(client.getSocket(), client.getNickname(), client.getStatus());
		oss << " bytes=" << len << " ";

		if (g_colors) oss << cWhite();
		oss << visibleBuf(buf, len);
		if (g_colors) oss << cReset();

		printLine(oss.str());
	}

	void stateAuthOk(const Client& client)
	{
		if (!g_enabled || !(g_flags & LOG_INTERNAL))
			return;

		std::ostringstream oss;
		oss << "[" + nowTimeMs() + "] ";
		if (g_colors) oss << cDim();
		oss << "STATE AUTH_OK ";
		if (g_colors) oss << cReset();
		oss << fmtIdent(client.getSocket(), client.getNickname(), client.getStatus());
		printLine(oss.str());
	}

	void stateAuthFail(const Client& client)
	{
		if (!g_enabled || !(g_flags & LOG_INTERNAL))
			return;

		std::ostringstream oss;
		oss << "[" + nowTimeMs() + "] ";
		if (g_colors) oss << cDim();
		oss << "STATE AUTH_FAIL ";
		if (g_colors) oss << cReset();
		oss << fmtIdent(client.getSocket(), client.getNickname(), client.getStatus());
		printLine(oss.str());
	}

	void stateRegistered(const Client& client)
	{
		if (!g_enabled || !(g_flags & LOG_INTERNAL))
			return;

		std::ostringstream oss;
		oss << "[" + nowTimeMs() + "] ";
		if (g_colors) oss << cDim();
		oss << "STATE REGISTERED ";
		if (g_colors) oss << cReset();
		oss << fmtIdent(client.getSocket(), client.getNickname(), client.getStatus());
		printLine(oss.str());
	}

	void nickChanged(const Client& client, const std::string& oldNick, const std::string& newNick)
	{
		if (!g_enabled || !(g_flags & LOG_INTERNAL))
			return;

		std::ostringstream oss;
		oss << "[" + nowTimeMs() + "] ";
		if (g_colors) oss << cDim();
		oss << "NICK ";
		if (g_colors) oss << cReset();
		oss << fmtIdent(client.getSocket(), client.getNickname(), client.getStatus());
		oss << " " << (oldNick.empty() ? "*" : oldNick) << " -> " << (newNick.empty() ? "*" : newNick);
		printLine(oss.str());
	}

	void joined(const Client& client, const std::string& chanName)
	{
		if (!g_enabled || !(g_flags & LOG_INTERNAL))
			return;

		std::ostringstream oss;
		oss << "[" + nowTimeMs() + "] ";
		if (g_colors) oss << cDim();
		oss << "JOIN ";
		if (g_colors) oss << cReset();
		oss << fmtIdent(client.getSocket(), client.getNickname(), client.getStatus());
		oss << " " << chanName;
		printLine(oss.str());
	}

	void parted(const Client& client, const std::string& chanName, const std::string& reason)
	{
		if (!g_enabled || !(g_flags & LOG_INTERNAL))
			return;

		std::ostringstream oss;
		oss << "[" + nowTimeMs() + "] ";
		if (g_colors) oss << cDim();
		oss << "PART ";
		if (g_colors) oss << cReset();
		oss << fmtIdent(client.getSocket(), client.getNickname(), client.getStatus());
		oss << " " << chanName;
		if (!reason.empty())
			oss << " :" << reason;
		printLine(oss.str());
	}

	void kicked(const Client& actor, const std::string& targetNick, const std::string& chanName, const std::string& reason)
	{
		if (!g_enabled || !(g_flags & LOG_INTERNAL))
			return;

		std::ostringstream oss;
		oss << "[" + nowTimeMs() + "] ";
		if (g_colors) oss << cDim();
		oss << "KICK ";
		if (g_colors) oss << cReset();
		oss << fmtIdent(actor.getSocket(), actor.getNickname(), actor.getStatus());
		oss << " " << chanName << " " << targetNick;
		if (!reason.empty())
			oss << " :" << reason;
		printLine(oss.str());
	}

	void invited(const Client& actor, const std::string& targetNick, const std::string& chanName)
	{
		if (!g_enabled || !(g_flags & LOG_INTERNAL))
			return;

		std::ostringstream oss;
		oss << "[" + nowTimeMs() + "] ";
		if (g_colors) oss << cDim();
		oss << "INVITE ";
		if (g_colors) oss << cReset();
		oss << fmtIdent(actor.getSocket(), actor.getNickname(), actor.getStatus());
		oss << " " << targetNick << " -> " << chanName;
		printLine(oss.str());
	}

	void topicSet(const Client& actor, const std::string& chanName, const std::string& topic)
	{
		if (!g_enabled || !(g_flags & LOG_INTERNAL))
			return;

		std::ostringstream oss;
		oss << "[" + nowTimeMs() + "] ";
		if (g_colors) oss << cDim();
		oss << "TOPIC ";
		if (g_colors) oss << cReset();
		oss << fmtIdent(actor.getSocket(), actor.getNickname(), actor.getStatus());
		oss << " " << chanName << " :" << visibleLine(topic);
		printLine(oss.str());
	}

	void topicCleared(const Client& actor, const std::string& chanName)
	{
		if (!g_enabled || !(g_flags & LOG_INTERNAL))
			return;

		std::ostringstream oss;
		oss << "[" + nowTimeMs() + "] ";
		if (g_colors) oss << cDim();
		oss << "TOPIC ";
		if (g_colors) oss << cReset();
		oss << fmtIdent(actor.getSocket(), actor.getNickname(), actor.getStatus());
		oss << " " << chanName << " :<cleared>";
		printLine(oss.str());
	}

	void snapshotNow(const Server& server)
	{
		(void)server;
		if (!g_enabled || !(g_flags & LOG_SNAPSHOT))
			return;

		std::ostringstream oss;
		oss << "[" + nowTimeMs() + "] ";
		if (g_colors) oss << cGray();
		oss << "SNAPSHOT ";
		if (g_colors) oss << cReset();
		oss << "(todo) expose const getters on Server for clients/channels";
		printLine(oss.str());
	}

	void snapshotMaybe(const Server& server)
	{
		if (!g_enabled || !(g_flags & LOG_SNAPSHOT))
			return;

		std::time_t now = std::time(NULL);
		if (g_lastSnapshot == 0 || (int)(now - g_lastSnapshot) >= g_snapshotInterval)
		{
			g_lastSnapshot = now;
			snapshotNow(server);
		}
	}
}
