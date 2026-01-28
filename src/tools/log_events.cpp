// ===== FILE: src/tools/log_events.cpp =====
#include "log.hpp"
#include "Client.hpp"
#include <iostream>
#include <sstream>
#include <string>

namespace log {

	/*
	** ============================================================================
	** Internal state
	** ============================================================================
	*/

	static bool g_enabled = true;
	static int g_flags = LOG_NONE;
	static std::string g_serverName = "OhYeahServer";

	static void printLine(const std::string& s)
	{
		std::cout << s << std::endl;
	}

	static bool timeEnabled(void)
	{
		return (g_flags & LOG_TIME) != 0;
	}

	static bool humanEnabled(void)
	{
		return g_enabled && ((g_flags & LOG_HUMAN) != 0);
	}

	static bool netEnabled(void)
	{
		return g_enabled && ((g_flags & LOG_NETWORK) != 0);
	}

	static bool internalEnabled(void)
	{
		return g_enabled && ((g_flags & LOG_INTERNAL) != 0);
	}

	static bool anyEnabled(void)
	{
		return g_enabled && (humanEnabled() || netEnabled() || internalEnabled());
	}
	static bool hexdumpEnabled(void)
	{
		return g_enabled && ((g_flags & LOG_HEXDUMP) != 0);
	}

	static bool processEnabled(void)
	{
		return g_enabled && (humanEnabled() || internalEnabled());
	}

	static std::string timePrefix(void)
	{
		return fmtTimePrefix(timeEnabled());
	}

	/*
	** ============================================================================
	** USERBAND helpers (network + human)
	** ============================================================================
	*/

	static bool isBotClient(const Client& c)
	{
		return c.getSocket() < 0;
	}

	static const char* state4FromClient(const Client& c)
	{
		Client::State st = c.getStatus();

		if (st == Client::STATE_NEW)
			return "NEW ";
		if (st == Client::STATE_AUTH)
			return "AUTH";
		if (st == Client::STATE_REGISTERED)
			return "REG ";
		return "??? ";
	}

	static const char* stateStyleFromClient(const Client& c)
	{
		Client::State st = c.getStatus();

		if (st == Client::STATE_NEW)
			return stateNewStyle();
		if (st == Client::STATE_AUTH)
			return stateAuthStyle();
		if (st == Client::STATE_REGISTERED)
			return stateRegStyle();
		return stateUnknownStyle();
	}
	
	std::string userbandFromClient(const Client& c)
	{
		return fmtUserband(c.getSocket(), isBotClient(c), c.getNickname(),
			state4FromClient(c), stateStyleFromClient(c));
	}
	/*
	** ============================================================================
	** OUT numeric classification (ERR tag on OUT lines)
	** ============================================================================
	*/

	static OutClass classifyOutLine(const std::string& raw)
	{
		size_t i = 0;

		while (i < raw.size() && (raw[i] == ' ' || raw[i] == '\t'))
			++i;
		if (i < raw.size() && raw[i] == ':') {
			while (i < raw.size() && raw[i] != ' ')
				++i;
			while (i < raw.size() && raw[i] == ' ')
				++i;
		}
		if (i + 2 >= raw.size())
			return log::OUT_PLAIN;
		if (raw[i] < '0' || raw[i] > '9')
			return log::OUT_PLAIN;
		if (raw[i + 1] < '0' || raw[i + 1] > '9')
			return log::OUT_PLAIN;
		if (raw[i + 2] < '0' || raw[i + 2] > '9')
			return log::OUT_PLAIN;

		if (raw[i] == '4' || raw[i] == '5')
			return log::OUT_ERR;
		return log::OUT_RPL;
	}
	/*
	** ============================================================================
	** Public configuration API
	** ============================================================================
	*/

	void init(int flags, bool colors)
	{
		g_flags = flags;
		setColors(colors);
		g_enabled = true;
	}

	void setEnabled(bool enabled) { g_enabled = enabled; }
	bool enabled(void) { return g_enabled; }

	void setFlags(int flags) { g_flags = flags; }
	int flags(void) { return g_flags; }

	void setServerName(const std::string& name)
	{
		if (!name.empty())
			g_serverName = name;
	}

	const std::string& serverName(void) { return g_serverName; }

	/*
	** ============================================================================
	** Banners (called by server loop, never from recvChunk/sendChunk)
	** ============================================================================
	*/

	static const char* bannerStyleForKind(BannerKind kind)
	{
		if (kind == BANNER_LOOP)
			return bannerLoopStyle();
		if (kind == BANNER_RECV)
			return bannerRecvStyle();
		if (kind == BANNER_PROCESS)
			return bannerProcessStyle();
		if (kind == BANNER_SEND)
			return bannerSendStyle();
		return grayStyle();
	}

	void bannerLine(BannerKind kind, const std::string& title)
	{
		const size_t w = 70;
		const char* st = bannerStyleForKind(kind);

		printLine(std::string(st) + fmtBannerLine(title, w) + reset());
	}

	void bannerLoop(void)
	{
		if (!anyEnabled())
			return;
		bannerLine(BANNER_LOOP, "<==================== SELECT LOOP ====================>");
		printLine("");
	}

	void bannerRecvBegin(void)
	{
		if (!netEnabled())
			return;
		bannerLine(BANNER_RECV, "------------------------------ RECV ------------------------------");
	}

	void bannerRecvEnd(void)
	{
		const size_t w = 70;

		if (!netEnabled())
			return;
		printLine(std::string(bannerRecvStyle()) + fmtRuleLine(w, '-') + reset());
		printLine("");
	}

	void bannerProcessBegin(void)
	{
		if (!processEnabled())
			return;
		bannerLine(BANNER_PROCESS, "---------------------------- PROCESS -----------------------------");
	}

	void bannerProcessEnd(void)
	{
		const size_t w = 70;

		if (!processEnabled())
			return;
		printLine(std::string(bannerProcessStyle()) + fmtRuleLine(w, '-') + reset());
		printLine("");
	}

	void bannerSendBegin(void)
	{
		if (!netEnabled())
			return;
		bannerLine(BANNER_SEND, "------------------------------ SEND ------------------------------");
	}

	void bannerSendEnd(void)
	{
		const size_t w = 70;

		if (!netEnabled())
			return;
		printLine(std::string(bannerSendStyle()) + fmtRuleLine(w, '-') + reset());
		printLine("");
	}

	/*
	** ============================================================================
	** Network transport (server sockets)
	** ============================================================================
	*/

	void sockOpen(int fd)
	{
		std::ostringstream oss;

		if (!netEnabled())
			return;
		oss << timePrefix();
		oss << grayStyle() << "SOCKET opened (fd=" << fd << ")." << reset();
		printLine(oss.str());
	}

	void sockClose(int fd, const std::string& reason)
	{
		std::ostringstream oss;

		if (!netEnabled())
			return;
		oss << timePrefix();
		oss << grayStyle() << "SOCKET closed (fd=" << fd << ")";
		if (!reason.empty())
			oss << " reason=" << reason;
		oss << "." << reset();
		printLine(oss.str());
	}

	void clientAccepted(const Client& client)
	{
		std::ostringstream oss;

		if (!netEnabled())
			return;
		oss << timePrefix();
		oss << grayStyle() << "CLIENT connected " << userbandFromClient(client) << "." << reset();
		printLine(oss.str());
	}

	void clientRemoved(const Client& client, const std::string& reason)
	{
		std::ostringstream oss;

		if (!netEnabled())
			return;
		oss << timePrefix();
		oss << grayStyle() << "CLIENT" << userbandFromClient(client) << " disconnected ";
		if (!reason.empty())
			oss << " reason=" << reason;
		oss << "." << reset();
		printLine(oss.str());
	}

	/*
	** ============================================================================
	** Network payload (raw bytes)
	** ============================================================================
	*/

	void recvChunk(const Client& client, const char* buf, int len)
	{
		std::ostringstream oss;
		std::string payload;

		if (!netEnabled())
			return;

		payload = visibleBuf(buf, len);

		oss << payloadStyle();
		oss << timePrefix();
		oss << userbandFromClient(client) << " ";
		oss << fmtLenTag(len) << "    ";
		oss << "   <=        ||>";
		oss << payload;
		oss << reset();

		printLine(oss.str());
		if (hexdumpEnabled() && buf)
			printLine(hexDump(std::string(buf, (size_t)len), (size_t)len));
	}

	void sendChunk(const Client& client, const char* buf, int len)
	{
		std::ostringstream oss;
		std::string payload;

		if (!netEnabled())
			return;

		payload = visibleBuf(buf, len);

		oss << payloadStyle();
		oss << timePrefix();
		oss << userbandFromClient(client) << " ";
		oss << fmtLenTag(len) << "    ";
		oss << "   =>        ||>";
		oss << payload;
		oss << reset();

		printLine(oss.str());
		if (hexdumpEnabled() && buf)
			printLine(hexDump(std::string(buf, (size_t)len), (size_t)len));
	}

	/*
	** ============================================================================
	** Server mutations (PROCESS section only)
	** ============================================================================
	*/

	static std::string nickOrStar(const std::string& nick)
	{
		if (nick.empty())
			return "*";
		return nick;
	}

	void channelCreated(const std::string& chanName)
	{
		std::ostringstream oss;

		if (!internalEnabled())
			return;
		oss << timePrefix();
		oss << payloadStyle() << "channel " << chanName << " created." << reset();
		printLine(oss.str());
	}

	void channelDestroyed(const std::string& chanName)
	{
		std::ostringstream oss;

		if (!internalEnabled())
			return;
		oss << timePrefix();
		oss << payloadStyle() << "channel " << chanName << " destroyed." << reset();
		printLine(oss.str());
	}

	void stateAuthOk(const Client& client)
	{
		std::ostringstream oss;

		if (!internalEnabled())
			return;
		oss << timePrefix();
		oss << payloadStyle() << "user " << nickOrStar(client.getNickname()) << " authenticated." << reset();
		printLine(oss.str());
	}

	void stateAuthFail(const Client& client)
	{
		std::ostringstream oss;

		if (!internalEnabled())
			return;
		oss << timePrefix();
		oss << payloadStyle() << "user " << nickOrStar(client.getNickname()) << " authentication failed." << reset();
		printLine(oss.str());
	}

	void stateRegistered(const Client& client)
	{
		std::ostringstream oss;

		if (!internalEnabled())
			return;
		oss << timePrefix();
		oss << payloadStyle() << "user " << nickOrStar(client.getNickname()) << " registered." << reset();
		printLine(oss.str());
	}

	void nickChanged(const Client& client, const std::string& oldNick, const std::string& newNick)
	{
		std::ostringstream oss;

		if (!internalEnabled())
			return;
		oss << timePrefix();
		oss << payloadStyle() << "user " << nickOrStar(oldNick) << " changed nick to " << nickOrStar(newNick) << "." << reset();
		printLine(oss.str());
		(void)client;
	}

	void joined(const Client& client, const std::string& chanName)
	{
		std::ostringstream oss;

		if (!internalEnabled())
			return;
		oss << timePrefix();
		oss << payloadStyle() << "user " << nickOrStar(client.getNickname()) << " joined channel " << chanName << "." << reset();
		printLine(oss.str());
	}

	void parted(const Client& client, const std::string& chanName, const std::string& reason)
	{
		std::ostringstream oss;

		if (!internalEnabled())
			return;
		oss << timePrefix();
		oss << payloadStyle() << "user " << nickOrStar(client.getNickname()) << " left channel " << chanName;
		if (!reason.empty())
			oss << " (" << visibleLine(reason) << ")";
		oss << "." << reset();
		printLine(oss.str());
	}

	void kicked(const Client& actor, const std::string& targetNick, const std::string& chanName, const std::string& reason)
	{
		std::ostringstream oss;

		if (!internalEnabled())
			return;
		oss << timePrefix();
		oss << payloadStyle() << "user " << nickOrStar(actor.getNickname()) << " kicked " << nickOrStar(targetNick)
			<< " from channel " << chanName;
		if (!reason.empty())
			oss << " (" << visibleLine(reason) << ")";
		oss << "." << reset();
		printLine(oss.str());
	}

	void invited(const Client& actor, const std::string& targetNick, const std::string& chanName)
	{
		std::ostringstream oss;

		if (!internalEnabled())
			return;
		oss << timePrefix();
		oss << payloadStyle() << "user " << nickOrStar(actor.getNickname()) << " invited " << nickOrStar(targetNick)
			<< " to channel " << chanName << "." << reset();
		printLine(oss.str());
	}

	void topicSet(const Client& actor, const std::string& chanName, const std::string& topic)
	{
		std::ostringstream oss;

		if (!internalEnabled())
			return;
		oss << timePrefix();
		oss << payloadStyle() << "user " << nickOrStar(actor.getNickname()) << " set topic on " << chanName << "." << reset();
		printLine(oss.str());
		(void)topic;
	}

	void topicCleared(const Client& actor, const std::string& chanName)
	{
		std::ostringstream oss;

		if (!internalEnabled())
			return;
		oss << timePrefix();
		oss << payloadStyle() << "user " << nickOrStar(actor.getNickname()) << " cleared topic on " << chanName << "." << reset();
		printLine(oss.str());
	}

	/*
	** ============================================================================
	** Human protocol view (IN/OUT)
	** ============================================================================
	*/

	void in(const Client& client, const std::string& line)
	{
		std::ostringstream oss;

		if (!humanEnabled())
			return;
		oss << timePrefix();
		oss << userbandFromClient(client) << " ";
		oss << inTagStyle() << "IN          <=" << reset();
		oss << "        ||>" << visibleLine(line) << reset();
		printLine(oss.str());
	}

	void out(const Client& client, const std::string& line)
	{
		std::ostringstream oss;
		log::OutClass cls;

		if (!humanEnabled())
			return;
		cls = classifyOutLine(line);

		oss << timePrefix();
		oss << userbandFromClient(client) << " ";
		if (cls == log::OUT_PLAIN)
			oss << outTagStyle() << "OUT (STD)   =>";
		else if (cls == log::OUT_RPL)
			oss << rplTagStyle() << "OUT (RPL)   =>";
		else if (cls == log::OUT_ERR)
			oss << errTagStyle() << "OUT (ERR)   =>";
		oss << "        ||>" << reset() << visibleLine(line) << reset();
		printLine(oss.str());
	}
}
