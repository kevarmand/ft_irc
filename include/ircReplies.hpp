#ifndef IRCREPLIES_HPP
# define IRCREPLIES_HPP

# include <string>

# include "clientIO.hpp"

class Client;
class Channel;

namespace irc
{
	enum ReplyId
	{
		/* ================= ERR_* ================= */

		ERR_NOSUCHNICK,          // 401
		ERR_NOSUCHSERVER,        // 402
		ERR_NOSUCHCHANNEL,       // 403
		ERR_CANNOTSENDTOCHAN,    // 404
		ERR_NOORIGIN,            // 409
		ERR_NORECIPIENT,         // 411
		ERR_NOTEXTTOSEND,        // 412
		ERR_UNKNOWNCOMMAND,      // 421
		ERR_NONICKNAMEGIVEN,     // 431
		ERR_ERRONEUSNICKNAME,    // 432
		ERR_NICKNAMEINUSE,       // 433
		ERR_USERNOTINCHANNEL,    // 441
		ERR_NOTONCHANNEL,        // 442
		ERR_USERONCHANNEL,       // 443
		ERR_NOTREGISTERED,       // 451
		ERR_NEEDMOREPARAMS,      // 461
		ERR_ALREADYREGISTRED,    // 462
		ERR_PASSWDMISMATCH,      // 464
		ERR_CHANNELISFULL,       // 471
		ERR_UNKNOWNMODE,         // 472
		ERR_INVITEONLYCHAN,      // 473
		ERR_BADCHANNELKEY,       // 475
		ERR_BADCHANMASK,         // 476
		ERR_CHANOPRIVSNEEDED,    // 482

		/* ================= RPL_* ================= */

		RPL_WELCOME,             // 001
		RPL_CHANNELMODEIS,		 // 324				
		RPL_NOTOPIC,             // 331
		RPL_TOPIC,               // 332
		RPL_INVITING,            // 341
		RPL_NAMREPLY,            // 353
		RPL_ENDOFNAMES,          // 366

		REPLY_ID_COUNT
	};
	void setServerName(const std::string& name);
	const std::string& serverName(void);

	bool errWrongPassword(Client& c);
	bool errNotRegistered(Client& c);
	bool errNeedMoreParams(Client& c, const std::string& cmd);
	bool errAlreadyRegistered(Client& c);
	bool errErroneousNick(Client& c, const std::string& nickname);
	bool errNickInUse(Client& c, const std::string& nickname);
	bool errNoSuchChannel(Client& c, const std::string& channel);
	bool errBadChannelKey(Client& c, const std::string& channel);
	bool errInviteOnly(Client& c, const std::string& channel);
	bool errChannelIsFull(Client& c, const std::string& channel);
	bool errNoSuchNick(Client& c, const std::string& nick);
	bool errCannotSendToChan(Client& c, const std::string& channel);
	bool errNoTextToSend(Client& c);
	bool errNotOnChannel(Client& c, const std::string& channel);
	bool errChanOpPrivsNeeded(Client& c, const std::string& channel);
	bool errUserNotInChannel(Client& c, const std::string& nick, const std::string& channel);
	bool errUserOnChannel(Client& c, const std::string& nick, const std::string& channel);
	bool errUnknownCommand(Client& c, const std::string& cmd);
	bool errUnknownModeChar(Client& c, const std::string& modeChar);
	bool errNoRecipient(Client& c);
	bool errBadChanMask(Client& c, const std::string& channel);
	bool errNonicknameGiven(Client& c);
	bool errNoSuchServer(Client& c, const std::string& server);
	bool errNoOrigin(Client& c);


	bool rplWelcome(Client& c);
	bool rplChannelModeIs(Client& c, const Channel& chan);
	bool rplNoTopic(Client& c, const std::string& channel);
	bool rplTopic(Client& c, const std::string& channel, const std::string& topic);
	bool rplInviting(Client& c, const std::string& nick, const std::string& channel);
	bool rplNamReply(Client& c, const std::string& symbol, const std::string& channel, const std::string& names);
	bool rplEndOfNames(Client& c, const std::string& channel);

	void msgPrivmsgToUser(Client& from, Client& to, const std::string& text);
	void msgInviteUser(Client& from, Client& to, const std::string& channel);
	void msgPong(Client& to, const std::string& token);
	void msgCapLs(Client& client, const std::string& caps);
	void msgCapNak(Client& client, const std::string& reqCaps);
}

#endif