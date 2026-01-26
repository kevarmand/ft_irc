#include "Server.hpp"
#include "log.hpp"
#include <sys/socket.h>
#include <sstream>
#include <iomanip>
#include <cctype>
#include <cerrno>
#include <iostream>

// static std::string	hexDump(const std::string& data, size_t maxBytes)
// {
// 	std::ostringstream	oss;
// 	size_t				n;
// 	size_t				i;

// 	n = data.size();
// 	if (n > maxBytes)
// 		n = maxBytes;

// 	oss << std::hex << std::setfill('0');

// 	i = 0;
// 	while (i < n)
// 	{
// 		size_t	j;
// 		size_t	line;

// 		line = n - i;
// 		if (line > 16)
// 			line = 16;

// 		oss << std::setw(4) << i << "  ";

// 		j = 0;
// 		while (j < 16)
// 		{
// 			if (j < line)
// 				oss << std::setw(2) << (unsigned int)(unsigned char)data[i + j] << " ";
// 			else
// 				oss << "   ";
// 			if (j == 7)
// 				oss << " ";
// 			++j;
// 		}

// 		oss << " |";
// 		j = 0;
// 		while (j < line)
// 		{
// 			unsigned char	c;

// 			c = (unsigned char)data[i + j];
// 			if (std::isprint(c))
// 				oss << (char)c;
// 			else
// 				oss << ".";
// 			++j;
// 		}
// 		oss << "|\n";
// 		i += line;
// 	}
// 	return oss.str();
// }

void Server::sendReadyClients(fd_set &writeFds) {
	log::bannerSendBegin();
	for (size_t i = 0; i < _clients.size(); ++i) {
		Client &client = _clients[i];
		if (client.isBot())
			continue;
		if (client.isToDelete())
			continue;
		const int fd = client.getSocket();

		if (!client.hasPendingOutput())
			continue;
		if (!FD_ISSET(fd, &writeFds))
			continue;
		const std::string chunk = client.peekOut(512); // ou 1024, comme tu veux
		if (chunk.empty())
			continue;
		const ssize_t sent = ::send(fd, chunk.c_str(), chunk.size(), 0);
		if (sent > 0) {
			log::sendChunk(client, chunk.c_str(), (size_t)sent);
			client.consumeOut((size_t)sent);
		}
		else if (sent == 0) {
			dropClient(client, "Connection closed");
		}
		else {
			if (errno == EINTR || errno == EAGAIN || errno == EWOULDBLOCK)
				continue;
			dropClient(client, "Send error");
		}
	}
	log::bannerSendEnd();
}
