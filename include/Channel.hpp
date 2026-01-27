
#ifndef CHANNEL_H
#define CHANNEL_H


#include <string>
#include <vector>
#include <stdint.h>

class Client;

class Channel
{
	public:

		Channel(const std::string& name);
		Channel(Channel const & ref);
		Channel & operator=(Channel const & ref);
		~Channel();

		const std::string&			getName() const;

		const std::string&			getTopic() const;
		bool						setTopic(const std::string& topic);

		// ===== Storage = IDs only =====
		const std::vector<int64_t>&	getMemberIds() const;
		const std::vector<int64_t>&	getOperatorIds() const;
		const std::vector<int64_t>&	getGuestIds() const;

		bool						addMemberId(int64_t clientId);
		bool						removeMemberId(int64_t clientId);

		bool						addGuestId(int64_t clientId);
		bool						removeGuestId(int64_t clientId);
		bool						addOperatorId(int64_t clientId);
		bool						removeOperatorId(int64_t clientId);

		bool						isMemberId(int64_t clientId) const;
		bool						isOperatorId(int64_t clientId) const;
		bool						isGuestId(int64_t clientId) const;

		bool						isRemovable() const;

		// ===== Convenience wrappers (Client -> ID) =====
		bool						addMember(const Client& user);
		bool						removeMember(const Client& user);
		bool						addGuest(const Client& user);
		bool						removeGuest(const Client& user);

		bool						giveOperatorStatus(const Client& user);
		bool						removeOperatorStatus(const Client& user);

		bool						isMember(const Client& user) const;
		bool						isOperator(const Client& user) const;
		bool						isGuest(const Client& user) const;

		// ===== channel modes / flags =====
		const std::string&			getPassword(void) const;

		bool						getInviteOnly() const;
		void						setInviteOnly();
		void						removeInviteOnly();

		bool						getTopicRestriction() const;
		void						setTopicRestriction();
		void						removeTopicRestriction();

		bool						getPasswordRequired() const;
		void						setPasswordRequired();
		void						removePasswordRequired();
		void						setPassword(const std::string& password);
		bool						comparePassword(const std::string& password) const;

		bool						getIsLimit() const;
		int							getLimit() const;
		bool						setLimit(int limit);
		void						removeLimit();
		bool						isFull() const;

	private:
		std::string				_name;
		std::string				_topic;

		std::vector<int64_t>	_members;
		std::vector<int64_t>	_operators;
		std::vector<int64_t>	_guests;

		bool					_inviteOnly;
		bool					_topicRestriction;
		bool					_passwordRequired;
		std::string				_password;
		int						_limit;

	private:
		Channel();
};

#endif

