/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ServerBroadcast.cpp                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: you <you@you.42.fr>                          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/18 00:00:00 by you               #+#    #+#             */
/*   Updated: 2026/01/18 00:00:00 by you              ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "Server.hpp"
#include "ircBuild.hpp"
#include <algorithm>
#include "clientIO.hpp"


void Server::BroadcastToChannelMembers(const Channel& chan, const std::string& msg) {
	BroadcastToChannelMembers(chan, msg, -1);
}

void Server::BroadcastToChannelMembers(const Channel& chan, const std::string& msg, int64_t exceptId) {
	const std::vector<int64_t>& ids = chan.getMemberIds();
	size_t i = 0;

	while (i < ids.size()) {
		if (ids[i] != exceptId) {
			Client* target = findClientById(ids[i]);
			if (target)
				deliverLine(*target, msg);
		}
		++i;
	}
}

void Server::broadcastJoin(Channel& chan, Client& client) {
	BroadcastToChannelMembers(chan, irc::buildJoinMsg(client, chan));
}

void Server::broadcastPart(Channel& chan, Client& client, const std::string& reason) {
	BroadcastToChannelMembers(chan, irc::buildPartMsg(client, chan, reason));
}

void Server::broadcastKick(Channel& chan, Client& kicker, const std::string& target, const std::string& reason) {
	BroadcastToChannelMembers(chan, irc::buildKickMsg(kicker, chan, target, reason));
}

void Server::broadcastMode(Channel& chan, Client& client, const std::string& mode, const std::string& arg) {
	BroadcastToChannelMembers(chan, irc::buildModeMsg(client, chan, mode, arg));
}

void Server::broadcastTopic(Channel& chan, Client& client, const std::string& topic) {
	BroadcastToChannelMembers(chan, irc::buildTopicMsg(client, chan, topic));
}

void Server::sendPrivmsgChannel(Channel& chan, Client& from, const std::string& msg) {
	BroadcastToChannelMembers(chan, irc::buildPrivmsgToChannelMsg(from, chan, msg), from.getClientId());
}

void Server::broadcastQuitShared(Client& quitter, const std::string& reason) {
	const std::string msg = irc::buildQuitMsg(quitter, reason);
	const int64_t quitterId = quitter.getClientId();
	std::vector<int64_t> dests;
	size_t i = 0;

	while (i < _channels.size()) {
		const Channel& chan = _channels[i];
		if (chan.isMemberId(quitterId)) {
			const std::vector<int64_t>& ids = chan.getMemberIds();
			size_t j = 0;

			while (j < ids.size()) {
				if (ids[j] != quitterId)
					dests.push_back(ids[j]);
				++j;
			}
		}
		++i;
	}
	std::sort(dests.begin(), dests.end());
	dests.erase(std::unique(dests.begin(), dests.end()), dests.end());
	i = 0;
	while (i < dests.size()) {
		Client* target = findClientById(dests[i]);
		if (target)
			deliverLine(*target, msg);
		++i;
	}
}
