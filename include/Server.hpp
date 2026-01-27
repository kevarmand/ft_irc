#ifndef SERVER_HPP
#define SERVER_HPP

#include "Client.hpp"
#include "dispatcher.hpp"
#include "Channel.hpp"
#include <string>
#include <sys/select.h>
#include <vector>

#include "Bot.hpp"

class Server
{
	public:
		Server(int port, const std::string & password);
		~Server();

		void			removeClient(Client &client);
		void			dropClient(Client &client, const std::string &reason);
		void			purgeDeletedClients();
		
		void			run();

		//utilitaires CHANNEL
		Client			*findClientById(int64_t id);
		Client const	*findClientById(int64_t id) const;

		//log util
		std::string	buildServerStatus(void) const;

	private:
		//on interdit la copie
		Server(Server const & ref);
		Server & operator=(Server const & ref);

		//attributs
		int 					_port;
		std::string 			_password;
		int						_fdIdle;
		int						_listenSocket;
		std::vector<Client>		_clients;
		std::vector<Channel>	_channels;
		int64_t 				_nextClientId;

		friend class Bot;
		Bot						_bot;

		//methode private :
		void		setSelect(fd_set & readFds, fd_set & writeFds);
		void		setNewClient(fd_set & readFds);
		int 		setNonBlocking(int fd);
		int			setSocket();
		void		setServer();
		void		initBot();

		void		addClient(int socket);

		Channel&	createChannel(const std::string &name);
		void		removeChannel(Channel *chan);

		void		recvReadyClients(fd_set & readFds);
		bool		processClientLines(Client &client);
		void		processClientsCommands();
		void		sendReadyClients(fd_set &writeFds);


		//dispatcher
		e_cmd_status	dispatchOneCommand(Client &client, const std::vector<std::string> &args);

		e_cmd_status	handlePass(Client &client, const std::vector<std::string> &args);
		e_cmd_status	handleCap(Client &client, const std::vector<std::string> &args);
		e_cmd_status	handleNick(Client &client, const std::vector<std::string> &args);
		e_cmd_status	handleUser(Client &client, const std::vector<std::string> &args);
		e_cmd_status	handleQuit(Client &client, const std::vector<std::string> &args);
		e_cmd_status	handleJoin(Client &client, const std::vector<std::string> &args);
		e_cmd_status	handlePrivmsg(Client &client, const std::vector<std::string> &args);
		e_cmd_status	handleKick(Client &client, const std::vector<std::string> &args);
		e_cmd_status	handlePing(Client &client, const std::vector<std::string> &args);
		e_cmd_status	handleInvite(Client &client, const std::vector<std::string> &args);
		e_cmd_status	handleTopic(Client &client, const std::vector<std::string> &args);
		e_cmd_status	handleMode(Client &client, const std::vector<std::string> &args);
		e_cmd_status	handlePart(Client &client, const std::vector<std::string> &args);
		//pour creer les client avec un id unique


		//utilitaires CHANNEL
		Channel			*findChannelByName(const std::string &name);
		Channel const	*findChannelByName(const std::string &name) const;

	
		//chercher les membres d'un channel
		void			BroadcastToChannelMembers(const Channel& chan, const std::string& msg);
		void			BroadcastToChannelMembers(const Channel& chan, const std::string& msg, int64_t exceptId);
	


		//utilitaires CLIENT
		Client			*findClientByNickname(const std::string &nick);
		Client const	*findClientByNickname(const std::string &nick) const;



		//utilitaires NICK
		bool			nickAlreadyInUse(const std::string &nickname, const Client *except = NULL) const;

		//Broadcast utils
		void			broadcastJoin(Channel &chan, Client &client);
		void			broadcastPart(Channel &chan, Client &client, const std::string &reason);
		void			broadcastKick(Channel &chan, Client &client, const std::string &targetNick, const std::string &reason);
		void			broadcastMode(Channel &chan, Client &client, const std::string &mode, const std::string &arg);
		void			broadcastTopic(Channel &chan, Client &client, const std::string &topic);
		void			sendPrivmsgChannel(Channel &chan, Client &from, const std::string &msg);
		void			broadcastQuitShared(Client &client, const std::string &reason);
};


#endif