#ifndef LOG_HPP
#define LOG_HPP

#include <string>

class Client;
class Server;

namespace log
{
	enum e_flag
	{
		LOG_NONE     = 0,
		LOG_HUMAN    = 1 << 0,
		LOG_NETWORK  = 1 << 1,
		LOG_INTERNAL = 1 << 2,
		LOG_SNAPSHOT = 1 << 3
	};

	void init(int flags, bool colors);

	void setFlags(int flags);
	int  flags(void);

	void setEnabled(bool enabled);
	bool enabled(void);

	void setColors(bool enabled);
	bool colors(void);

	void setServerName(const std::string& name);
	const std::string& serverName(void);

	void setSnapshotIntervalSeconds(int seconds);
	int  snapshotIntervalSeconds(void);

	std::string visibleLine(const std::string& raw);
	std::string visibleBuf(const char* buf, int len);

	void sockOpen(int fd, const std::string& ipPort);
	void sockClose(int fd, const std::string& reason);

	void clientAccepted(const Client& client, const std::string& ipPort);
	void clientRemoved(const Client& client, const std::string& reason);

	void channelCreated(const std::string& chanName);
	void channelDestroyed(const std::string& chanName);

	void in(const Client& client, const std::string& line);
	void out(const Client& client, const std::string& line);

	void recvChunk(const Client& client, const char* buf, int len);
	void sendChunk(const Client& client, const char* buf, int len);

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

	void snapshotNow(const Server& server);
	void snapshotMaybe(const Server& server);
}

#endif
