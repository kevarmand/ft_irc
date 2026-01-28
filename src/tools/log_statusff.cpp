// ===== FILE: src/tools/log_status.cpp =====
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
		if (last != 0 && (now - last) < 30)
			return;
		last = now;

		std::cout << serv->buildServerStatus();
	}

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
** Visible length (ANSI-safe)
** ============================================================================
*/

static size_t visibleLenLocal(const std::string& s)
{
	size_t i = 0;
	size_t n = 0;

	while (i < s.size()) {
		if (s[i] == '\033' && (i + 1) < s.size() && s[i + 1] == '[') {
			i += 2;
			while (i < s.size() && s[i] != 'm')
				++i;
			if (i < s.size())
				++i;
			continue;
		}
		++n;
		++i;
	}
	return n;
}

static std::string trimVisibleLocal(const std::string& s, size_t w)
{
	std::string out;
	size_t i = 0;
	size_t n = 0;

	while (i < s.size() && n < w) {
		if (s[i] == '\033' && (i + 1) < s.size() && s[i + 1] == '[') {
			size_t start = i;

			i += 2;
			while (i < s.size() && s[i] != 'm')
				++i;
			if (i < s.size())
				++i;
			out.append(s.substr(start, i - start));
			continue;
		}
		out.push_back(s[i]);
		++n;
		++i;
	}
	return out;
}

/*
** ============================================================================
** Box primitives
** ============================================================================
*/

static std::string repeatUtf8Local(const char* s, size_t n)
{
	std::string out;

	while (n > 0) {
		out += s;
		--n;
	}
	return out;
}

static void boxSepLocal(std::ostringstream& oss, size_t w)
{
	oss << UTF8_LJUNC << repeatUtf8Local(UTF8_HLINE, w) << UTF8_RJUNC << "\n";
}

static std::string padRightVisibleLocal(const std::string& s, size_t w)
{
	size_t n = visibleLenLocal(s);

	if (n >= w)
		return trimVisibleLocal(s, w);
	return s + std::string(w - n, ' ');
}

static std::string centerVisibleLocal(const std::string& s, size_t w)
{
	size_t n = visibleLenLocal(s);
	size_t left;
	size_t right;

	if (n >= w)
		return trimVisibleLocal(s, w);
	left = (w - n) / 2;
	right = (w - n) - left;
	return std::string(left, ' ') + s + std::string(right, ' ');
}

static void boxTopLocal(std::ostringstream& oss, size_t w)
{
	oss << UTF8_CORNER_L << repeatUtf8Local(UTF8_HLINE, w) << UTF8_CORNER_R << "\n";
}

static void boxRowLocal(std::ostringstream& oss, size_t w, const std::string& cell)
{
	oss << UTF8_VLINE << padRightVisibleLocal(cell, w) << UTF8_VLINE << "\n";
}

static void boxBottomLocal(std::ostringstream& oss, size_t w)
{
	oss << UTF8_CORNER_BL << repeatUtf8Local(UTF8_HLINE, w) << UTF8_CORNER_BR << "\n";
}

/*
** ============================================================================
** Formatting helpers (local)
** ============================================================================
*/

static std::string nickOrStarLocal(const Client& c)
{
	if (c.getNickname().empty())
		return "*";
	return c.getNickname();
}

static std::string channelModesLocal(const Channel& chan)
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

static void appendNamesCommaLocal(std::ostringstream& line, const std::vector<std::string>& names)
{
	size_t i = 0;

	while (i < names.size()) {
		if (i > 0)
			line << ", ";
		line << names[i];
		++i;
	}
}

static void rowSectionLocal(std::ostringstream& oss, size_t w, const std::string& title)
{
	boxRowLocal(oss, w, std::string(log::boldStyle()) + std::string(log::fdStyle()) + title + log::reset());
}

/*
** ============================================================================
** Server status (render)
** ============================================================================
*/

std::string Server::buildServerStatus(void) const
{
	std::ostringstream oss;
	const size_t fallbackInner = 86;
	const size_t w = getTermInnerWidthLocal(fallbackInner);
	size_t i;
	size_t unnamed;

	boxTopLocal(oss, w);
	{
		std::string title = std::string(log::boldStyle()) + log::serverName() + log::reset();

		boxRowLocal(oss, w, centerVisibleLocal(title, w));
		boxSepLocal(oss, w);
	}

	rowSectionLocal(oss, w, "CLIENTS");

	i = 0;
	unnamed = 0;
	while (i < _clients.size()) {
		const Client& c = _clients[i];
		std::string line;

		if (c.getNickname().empty())
			++unnamed;

		line = "  ";
		line += log::userbandFromClient(c);
		boxRowLocal(oss, w, line);
		++i;
	}

	if (unnamed > 0) {
		std::ostringstream tmp;

		tmp << log::grayStyle() << "  " << unnamed << " unnamed clients" << log::reset();
		boxRowLocal(oss, w, tmp.str());
	}

	boxSepLocal(oss, w);
	rowSectionLocal(oss, w, "CHANNELS");

	i = 0;
	while (i < _channels.size()) {
		const Channel& chan = _channels[i];
		const std::vector<int64_t>& memberIds = chan.getMemberIds();
		const std::vector<int64_t>& guestIds = chan.getGuestIds();
		std::string modes;
		std::vector<std::string> members;
		size_t j;

		{
			std::ostringstream line;

			line << "  " << log::chanStyle() << chan.getName() << log::reset();
			boxRowLocal(oss, w, line.str());
		}

		modes = channelModesLocal(chan);
		if (!modes.empty()) {
			std::ostringstream line;

			line << "    " << log::modeStyle() << "[" << modes << "]" << log::reset();
			boxRowLocal(oss, w, line.str());
		}

		members.clear();
		j = 0;
		while (j < memberIds.size()) {
			const Client* u = this->findClientById(memberIds[j]);

			if (u) {
				std::ostringstream name;

				if (chan.isOperatorId(memberIds[j]))
					name << log::underlineStyle();
				name << nickOrStarLocal(*u) << log::reset();
				members.push_back(name.str());
			}
			++j;
		}

		if (!members.empty()) {
			std::ostringstream line;

			line << "    ";
			appendNamesCommaLocal(line, members);
			boxRowLocal(oss, w, line.str());
		}

		if (!guestIds.empty()) {
			std::vector<std::string> invitedNames;

			invitedNames.clear();
			j = 0;
			while (j < guestIds.size()) {
				const Client* u = this->findClientById(guestIds[j]);

				if (u)
					invitedNames.push_back(nickOrStarLocal(*u));
				++j;
			}

			if (!invitedNames.empty()) {
				std::ostringstream line;

				line << "    " << log::grayStyle() << "invited: ";
				appendNamesCommaLocal(line, invitedNames);
				line << log::reset();
				boxRowLocal(oss, w, line.str());
			}
		}

		if ((i + 1) < _channels.size())
			boxRowLocal(oss, w, "");
		++i;
	}

	boxBottomLocal(oss, w);
	oss << "\n";
	return oss.str();
}
