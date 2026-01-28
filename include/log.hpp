// ===== FILE: src/tools/log.hpp =====
#ifndef LOG_HPP
#define LOG_HPP

#include <string>

class Client;
class Server;

namespace log {

	enum LogFlags {
		LOG_NONE = 0,
		LOG_TIME = 1 << 0,
		LOG_HUMAN = 1 << 1,
		LOG_NETWORK = 1 << 2,
		LOG_INTERNAL = 1 << 3,
		LOG_HEXDUMP = 1 << 4
	};

	enum BannerKind {
		BANNER_LOOP,
		BANNER_RECV,
		BANNER_PROCESS,
		BANNER_SEND
	};

	enum OutClass {
		OUT_PLAIN = 0,
		OUT_RPL   = 1,
		OUT_ERR   = 2
	};

	void init(int flags, bool colors);
	void setEnabled(bool enabled);
	bool enabled(void);
	void setFlags(int flags);
	int flags(void);
	void setServerName(const std::string& name);
	const std::string& serverName(void);

	void setColors(bool enabled);
	bool colors(void);

	const char* reset(void);
	const char* timeStyle(void);
	const char* inTagStyle(void);
	const char* outTagStyle(void);
	const char* payloadStyle(void);
	const char* errTagStyle(void);
	const char* rplTagStyle(void);
	const char* grayStyle(void);
	const char* stateNewStyle(void);
	const char* stateAuthStyle(void);
	const char* stateRegStyle(void);
	const char* stateUnknownStyle(void);
	const char* fdStyle(void);
	const char* boldStyle(void);
	const char* dimStyle(void);
	const char* underlineStyle(void);

	const char* chanStyle(void);
	const char* modeStyle(void);

	const char* bannerLoopStyle(void);
	const char* bannerRecvStyle(void);
	const char* bannerProcessStyle(void);
	const char* bannerSendStyle(void);

	std::string nowTimeMs(void);
	std::string padOrTrim(const std::string& s, size_t w);
	std::string visibleLine(const std::string& raw);
	std::string visibleBuf(const char* buf, int len);

	std::string userbandFromClient(const Client& c);
	std::string fmtUserband(int fd, bool isBot, const std::string& nick, const char* state4, const char* stateStyle);
	std::string fmtTimePrefix(bool enabled);
	std::string fmtDashBanner(const std::string& title, size_t w);
	std::string fmtChevronBanner(const std::string& title, size_t w);
	std::string fmtBannerLine(const std::string& title, size_t w);
	std::string fmtRuleLine(size_t w, char c);
	std::string fmtLenTag(int len);
	std::string hexDump(const std::string& data, size_t maxBytes);

	void bannerLine(BannerKind kind, const std::string& title);
	void bannerLoop(void);
	void bannerRecvBegin(void);
	void bannerRecvEnd(void);
	void bannerProcessBegin(void);
	void bannerProcessEnd(void);
	void bannerSendBegin(void);
	void bannerSendEnd(void);

	void sockOpen(int fd);
	void sockClose(int fd, const std::string& reason);
	void clientAccepted(const Client& client);
	void clientRemoved(const Client& client, const std::string& reason);

	void recvChunk(const Client& client, const char* buf, int len);
	void sendChunk(const Client& client, const char* buf, int len);

	void channelCreated(const std::string& chanName);
	void channelDestroyed(const std::string& chanName);
	void stateAuthOk(const Client& client);
	void stateAuthFail(const Client& client);
	void stateRegistered(const Client& client);

	void nickChanged(const Client& client, const std::string& oldNick, const std::string& newNick);
	void joined(const Client& client, const std::string& chanName);
	void parted(const Client& client, const std::string& chanName, const std::string& reason);
	void kicked(const Client& actor, const std::string& targetNick, const std::string& chanName, const std::string& reason);
	void invited(const Client& actor, const std::string& targetNick, const std::string& chanName);
	void topicSet(const Client& actor, const std::string& chanName, const std::string& topic);
	void topicCleared(const Client& actor, const std::string& chanName);

	void in(const Client& client, const std::string& line);
	void out(const Client& client, const std::string& line);

	void	printServerStatus(const Server* serv);
}

#endif
