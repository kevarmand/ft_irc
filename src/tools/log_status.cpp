#define UTF8_VLINE     "\xE2\x94\x82"  // │
#define UTF8_HLINE     "\xE2\x94\x80"  // ─
#define UTF8_CORNER_L  "\xE2\x94\x8C"  // ┌
#define UTF8_CORNER_R  "\xE2\x94\x90"  // ┐
#define UTF8_CORNER_BL "\xE2\x94\x94"  // └
#define UTF8_CORNER_BR "\xE2\x94\x98"  // ┘
#define UTF8_LJUNC     "\xE2\x94\x9C"  // ├
#define UTF8_RJUNC     "\xE2\x94\xA4"  // ┤

#include "log.hpp"
#include "Server.hpp"
#include "Client.hpp"
#include "Channel.hpp"

#include <ctime>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

#include <sys/ioctl.h>
#include <unistd.h>


namespace log {

	static bool refreshEnabled(void)
	{
		if (!enabled())
			return false;
		return (flags() & LOG_INTERNAL) != 0;
	}

	void printServerStatus(const Server* serv)
	{
		static time_t last = 0;
		time_t now;

		if (!serv)
			return;
		if (!refreshEnabled())
			return;

		now = ::time(NULL);
		if (last != 0 && (now - last) < 5)
			return;
		last = now;

		std::cout << serv->buildServerStatus();
	}

}

/*
** ============================================================================
** buffer line helper
** ============================================================================
*/

struct s_bufferLine {
	std::string line;
	size_t lineWidth;
	size_t index;
};

static void beginLine(s_bufferLine& line)
{
	line.line.clear();
	line.line += UTF8_VLINE;
	line.index = 1;
}

static void addTextTrunc(s_bufferLine& line, const std::string& text, size_t textWidth)
{
	size_t maxWrite;

	if (line.lineWidth < 2)
		return;
	if (line.index >= line.lineWidth - 1)
		return;

	maxWrite = (line.lineWidth - 1) - line.index;
	if (textWidth > maxWrite)
		textWidth = maxWrite;
	if (textWidth == 0)
		return;

	line.line += text;
	line.index += textWidth;
}

static void flushLine(std::ostringstream& oss, s_bufferLine& line)
{
	size_t target;
	size_t pad;

	if (line.lineWidth < 2)
		return;

	target = line.lineWidth - 1;
	if (line.index > target)
		line.index = target;

	pad = target - line.index;
	oss << line.line;
	if (pad > 0)
		oss << std::string(pad, ' ');
	oss << log::reset() << UTF8_VLINE << "\n";
}

static void addListItem(std::ostringstream& oss, s_bufferLine& line,
	const std::string& item, size_t itemWidth)
{
	size_t need;

	need = itemWidth + 2;
	if (line.index + need > line.lineWidth - 1) {
		flushLine(oss, line);
		beginLine(line);
	}
	if (line.index + need > line.lineWidth - 1)
		itemWidth = (line.lineWidth - 1) - line.index - 2;
	if (itemWidth > 0) {
		line.line += item;
		line.index += itemWidth;
	}
	if (line.index + 2 <= line.lineWidth - 1) {
		line.line += ", ";
		line.index += 2;
	}
}

static void writeTextLine(std::ostringstream& oss, s_bufferLine& line,
	const std::string& text, size_t textWidth)
{
	beginLine(line);
	addTextTrunc(line, text, textWidth);
	flushLine(oss, line);
}

static void writeSectionLabel(std::ostringstream& oss, s_bufferLine& line,
	const std::string& label)
{
	const std::string text = std::string(log::boldStyle())
		+ std::string(log::underlineStyle())
		+ std::string(log::fdStyle())
		+ label
		+ log::reset();

	writeTextLine(oss, line, text, label.size());
}

/*
** ============================================================================
** Terminal width
** ============================================================================
*/

static size_t getTermInnerWidthLocal(size_t fallbackInner)
{
	struct winsize ws;
	size_t cols;

	if (::ioctl(STDOUT_FILENO, TIOCGWINSZ, &ws) != 0)
		return fallbackInner;
	cols = ws.ws_col;
	if (cols < 20)
		return fallbackInner;
	if (cols <= 2)
		return fallbackInner;
	cols -= 2;
	if (cols < 40)
		cols = 40;
	if (cols > 140)
		cols = 140;
	return cols;
}

/*
** ============================================================================
** draw line 
** ============================================================================
*/

static std::string utf8Repeat(const char* s, size_t count)
{
	std::string out;

	while (count > 0) {
		out += s;
		--count;
	}
	return out;
}

static void drawTopLine(std::ostringstream& oss, size_t lineWidth)
{
	size_t inner;

	if (lineWidth < 2)
		return;
	inner = lineWidth - 2;
	oss << UTF8_CORNER_L << utf8Repeat(UTF8_HLINE, inner) << UTF8_CORNER_R << "\n";
}

static void drawSeparatorLine(std::ostringstream& oss, size_t lineWidth)
{
	size_t inner;

	if (lineWidth < 2)
		return;
	inner = lineWidth - 2;
	oss << UTF8_LJUNC << utf8Repeat(UTF8_HLINE, inner) << UTF8_RJUNC << "\n";
}

static void drawBottomLine(std::ostringstream& oss, size_t lineWidth)
{
	size_t inner;

	if (lineWidth < 2)
		return;
	inner = lineWidth - 2;
	oss << UTF8_CORNER_BL << utf8Repeat(UTF8_HLINE, inner) << UTF8_CORNER_BR << "\n";
}

/*
** ============================================================================
** Formatting helpers (local)
** ============================================================================
*/

static std::string nickOrStar(const Client& c)
{
	if (c.getNickname().empty())
		return "*";
	return c.getNickname();
}

static std::string channelModes(const Channel& chan)
{
	std::ostringstream oss;
	bool any = false;

	oss << "+";
	if (chan.getInviteOnly()) {
		oss << "i";
		any = true;
	}
	if (chan.getTopicRestriction()) {
		oss << "t";
		any = true;
	}
	if (chan.getPasswordRequired()) {
		oss << "k";
		any = true;
	}
	if (chan.getIsLimit()) {
		oss << "l";
		any = true;
	}
	if (!any)
		return "";
	if (chan.getPasswordRequired())
		oss << " " << chan.getPassword();
	if (chan.getIsLimit())
		oss << " " << chan.getLimit();
	return oss.str();
}
std::string Server::buildServerStatus(void) const
{
	std::ostringstream oss;
	struct s_bufferLine line;

	line.lineWidth = getTermInnerWidthLocal(86) + 2;

	drawTopLine(oss, line.lineWidth);

	// TITRE
	beginLine(line);
	{
		std::string title = "SERVER STATUS :" + log::serverName();
		size_t innerWidth = line.lineWidth - 2;
		size_t titleWidth = title.size();
		size_t nbSpace = 0;

		if (innerWidth > titleWidth)
			nbSpace = (innerWidth - titleWidth) / 2;

		addTextTrunc(line,
			std::string(nbSpace, ' ') + 
			std::string(log::boldStyle()) + std::string(log::underlineStyle()) +
			std::string(log::fdStyle()) +
			title + log::reset(),
			titleWidth + nbSpace);
		flushLine(oss, line);
	}

	// CLIENTS
	drawSeparatorLine(oss, line.lineWidth);
	std::ostringstream label;
	label << "CLIENTS (" << _clients.size() << ")";
	writeSectionLabel(oss, line, label.str());

	size_t i = 0;
	size_t unnamed = 0;
	while (i < _clients.size()) {
		const Client& c = _clients[i];
		std::string text;

		if (c.getNickname().empty())
			++unnamed;
		text = "  ";
		text += log::userbandFromClient(c);
		writeTextLine(oss, line, text, 23);
		++i;
	}

	if (unnamed > 0) {
		std::ostringstream tmp;
		std::string msg;

		tmp << "  " << unnamed << " unnamed clients";
		msg = std::string(log::grayStyle()) + tmp.str() + log::reset();
		writeTextLine(oss, line, msg, tmp.str().size());
	}

	// CHANNELS
	drawSeparatorLine(oss, line.lineWidth);
	label.str("");
	label << "CHANNELS (" << _channels.size() << ")";
	writeSectionLabel(oss, line, label.str());

	size_t ci = 0;
	while (ci < _channels.size()) {
		const Channel& chan = _channels[ci];
		const std::vector<int64_t>& memberIds = chan.getMemberIds();
		const std::vector<int64_t>& guestIds = chan.getGuestIds();
		std::string modes;

		// channel name
		{
			std::ostringstream text;
			size_t count = memberIds.size();

			text << "  " << chan.getName() << " (" << count << ")";
			count = text.str().size();

			writeTextLine(oss, line, std::string(log::chanStyle()) + text.str() + log::reset(),
				count);
		}

		// modes
		modes = channelModes(chan);
		if (!modes.empty()) {
			std::string text;

			text = "    ";
			text += std::string(log::modeStyle()) + "[" + modes + "]" + log::reset();
			writeTextLine(oss, line, text, 4 + 2 + modes.size());
		}

		// members (use addListItem)
		if (!memberIds.empty()) {
			size_t j = 0;

			beginLine(line);
			addTextTrunc(line, "    ", 4);
			while (j < memberIds.size()) {
				const Client* u = this->findClientById(memberIds[j]);
				std::string nick;
				std::string decorated;
				size_t nickWidth;

				if (!u) {
					++j;
					continue;
				}

				nick = nickOrStar(*u);
				nickWidth = nick.size();

				decorated.clear();
				if (chan.isOperatorId(memberIds[j]))
					decorated += log::underlineStyle();
				decorated += nick;
				decorated += log::reset();

				addListItem(oss, line, decorated, nickWidth);
				++j;
			}
			flushLine(oss, line);
		}

		// invited (keep manual wrap to preserve "invited:" prefix)
		if (!guestIds.empty()) {
			size_t j = 0;
			bool any = false;

			beginLine(line);
			addTextTrunc(line, std::string(log::grayStyle()) + "    invited: ", 13);
			while (j < guestIds.size()) {
				const Client* u = this->findClientById(guestIds[j]);
				std::string nick;
				size_t nickWidth;

				if (!u) {
					++j;
					continue;
				}
				any = true;

				nick = nickOrStar(*u);
				nickWidth = nick.size();

				if (line.index + nickWidth + 2 > line.lineWidth - 1) {
					flushLine(oss, line);
					beginLine(line);
					addTextTrunc(line, std::string(log::grayStyle()) + "    invited: ", 13);
				}
				addTextTrunc(line, nick, nickWidth);
				addTextTrunc(line, ", ", 2);
				++j;
			}
			if (any) {
				addTextTrunc(line, log::reset(), 0);
				flushLine(oss, line);
			}
		}

		if (ci + 1 < _channels.size())
			writeTextLine(oss, line, "", 0);
		++ci;
	}

	drawBottomLine(oss, line.lineWidth);
	oss << "\n";
	return oss.str();
}
