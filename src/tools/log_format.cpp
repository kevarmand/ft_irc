// ===== FILE: src/tools/log_format.cpp =====
#include "log.hpp"
#include <cstdio>
#include <ctime>
#include <sstream>
#include <string>
#include <sys/time.h>
#include <cctype>
#include <iomanip>

namespace log {

	/*
	** ============================================================================
	** Time
	** ============================================================================
	*/

	std::string nowTimeMs(void)
	{
		struct timeval tv;
		std::tm* tm;
		char buf[64];

		::gettimeofday(&tv, NULL);
		tm = ::localtime(&tv.tv_sec);
		std::sprintf(buf, "%02d:%02d:%02d.%03ld",
			tm->tm_hour, tm->tm_min, tm->tm_sec, (long)(tv.tv_usec / 1000));
		return std::string(buf);
	}

	std::string fmtTimePrefix(bool enabled)
	{
		if (!enabled)
			return "";
		return std::string(timeStyle()) + "[" + nowTimeMs() + "] " + reset();
	}

	/*
	** ============================================================================
	** Basic helpers
	** ============================================================================
	*/

	static std::string padOrTrimLocal(const std::string& s, size_t w)
	{
		if (s.size() == w)
			return s;
		if (s.size() > w)
			return s.substr(0, w);
		return s + std::string(w - s.size(), ' ');
	}

	std::string padOrTrim(const std::string& s, size_t w)
	{
		return padOrTrimLocal(s, w);
	}

	/*
	** ============================================================================
	** Visible rendering
	** ============================================================================
	*/

	std::string visibleLine(const std::string& raw)
	{
		std::ostringstream oss;
		size_t i;

		for (i = 0; i < raw.size(); ++i) {
			unsigned char c = static_cast<unsigned char>(raw[i]);

			if (c == '\r')
				oss << "\\r";
			else if (c == '\n')
				oss << "\\n";
			else if (c < 32 || c == 127) {
				char b[8];
				std::sprintf(b, "\\x%02X", (unsigned int)c);
				oss << b;
			} else {
				oss << raw[i];
			}
		}
		return oss.str();
	}

	std::string visibleBuf(const char* buf, int len)
	{
		if (!buf || len <= 0)
			return "";
		return visibleLine(std::string(buf, (size_t)len));
	}


	/*
	** ============================================================================
	** Hex dump (raw bytes)
	** ============================================================================
	*/

	std::string hexDump(const std::string& data, size_t maxBytes)
	{
		std::ostringstream oss;
		size_t n;
		size_t i;

		n = data.size();
		if (n > maxBytes)
			n = maxBytes;

		oss << std::hex << std::setfill('0');

		i = 0;
		while (i < n) {
			size_t j;
			size_t line;

			line = n - i;
			if (line > 16)
				line = 16;

			oss << std::setw(4) << i << "  ";

			j = 0;
			while (j < 16) {
				if (j < line)
					oss << std::setw(2) << (unsigned int)(unsigned char)data[i + j] << " ";
				else
					oss << "   ";
				if (j == 7)
					oss << " ";
				++j;
			}

			oss << " |";
			j = 0;
			while (j < line) {
				unsigned char c;

				c = (unsigned char)data[i + j];
				if (std::isprint(c))
					oss << (char)c;
				else
					oss << ".";
				++j;
			}
			oss << "|";
			if (i + line < n)
				oss << "\n";
			i += line;
		}
		return oss.str();
	}

	/*
	** ============================================================================
	** USERBAND: <FD4 NICK9 STATE4 >
	** ============================================================================
	*/

	static std::string fmtFd4Local(int fd, bool isBot)
	{
		std::ostringstream oss;

		if (isBot)
			return " BOT";
		if (fd < 0)
			return " ???";
		if (fd < 10)
			oss << "   " << fd;
		else if (fd < 100)
			oss << "  " << fd;
		else if (fd < 1000)
			oss << " " << fd;
		else
			oss << fd;
		return oss.str();
	}

	static std::string fmtNick9Local(const std::string& nick)
	{
		if (nick.empty())
			return padOrTrimLocal("*", 9);
		return padOrTrimLocal(nick, 9);
	}

	static std::string fmtState4Local(const char* s)
	{
		if (!s || !*s)
			return "??? ";
		return padOrTrimLocal(std::string(s), 4);
	}

	std::string fmtUserband(int fd, bool isBot, const std::string& nick, const char* state4, const char* stateStyle)
	{
		std::ostringstream oss;

		oss << "⟦";
		oss << fdStyle() << fmtFd4Local(fd, isBot) << reset();
		oss << " " << boldStyle();
		oss << fmtNick9Local(nick);
		oss << reset();
		oss << " ";
		oss << stateStyle << fmtState4Local(state4) << reset();
		oss << "⟧";
		oss << reset();
		return oss.str();
}

	/*
	** ============================================================================
	** Banners / rules
	** ============================================================================
	*/

	std::string fmtDashBanner(const std::string& title, size_t w)
	{
		std::string mid;
		size_t fill;
		size_t left;
		size_t right;

		if (w < 4)
			return "--";
		mid = " " + title + " ";
		if (mid.size() > w)
			mid = mid.substr(0, w);
		fill = w - mid.size();
		left = fill / 2;
		right = fill - left;
		return std::string(left, '-') + mid + std::string(right, '-');
	}

	std::string fmtChevronBanner(const std::string& title, size_t w)
	{
		std::string mid;
		size_t inner;
		size_t fill;
		size_t left;
		size_t right;

		if (w < 4)
			return "<>";
		inner = w - 2;
		mid = " " + title + " ";
		if (mid.size() > inner)
			mid = mid.substr(0, inner);
		fill = inner - mid.size();
		left = fill / 2;
		right = fill - left;
		return "<" + std::string(left, '=') + mid + std::string(right, '=') + ">";
	}

	std::string fmtBannerLine(const std::string& title, size_t w)
	{
		return fmtDashBanner(title, w);
	}

	std::string fmtRuleLine(size_t w, char c)
	{
		if (w == 0)
			return "";
		return std::string(w, c);
	}

	/*
	** ============================================================================
	** Chunk formatting (RECV/SEND)
	** ============================================================================
	*/

	std::string fmtLenTag(int len)
	{
		std::ostringstream oss;

		if (len < 0)
			len = 0;
		oss << "⟨";
		if (len < 10)
			oss << "  " << len;
		else if (len < 100)
			oss << " " << len;
		else
			oss << len;
		oss << "b⟩";
		return oss.str();
	}
}
