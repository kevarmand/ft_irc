#include "log.hpp"
#include <cstdlib>
#include <cerrno>
#include <iostream>
#include <string>

static int setPort(const char *s)
{
	char *end;
	long port;

	if (!s || !*s)
		return -1;
	errno = 0;
	port = std::strtol(s, &end, 10);
	if (errno != 0 || end == s || *end != '\0')
		return -1;
	if (port < 1 || port > 65535)
		return -1;
	return (int)port;
}

static void printUsage(const char *prog)
{
	std::cerr << "Usage: " << prog << " <port> <password> [options]\n";
	std::cerr << "Options:\n";
	std::cerr << "  --logs=default|full|debug   Preset log mode (default if omitted)\n";
	std::cerr << "  +<tihnx> / -<tihnx>         Add/remove flags (t=time i=internal h=human n=network x=hexdump)\n";
	std::cerr << "  --no-color                  Disable ANSI colors\n";
	std::cerr << "Examples:\n";
	std::cerr << "  " << prog << " 6667 pass\n";
	std::cerr << "  " << prog << " 6667 pass --logs=full -n\n";
	std::cerr << "  " << prog << " 6667 pass --logs=debug -x\n";
}

static bool applyPreset(const std::string& opt, int& flags)
{
	if (opt == "--logs=default") {
		flags = (log::LOG_TIME | log::LOG_INTERNAL);
		return true;
	}
	if (opt == "--logs=full") {
		flags = (log::LOG_TIME | log::LOG_INTERNAL | log::LOG_HUMAN | log::LOG_NETWORK);
		return true;
	}
	if (opt == "--logs=debug") {
		flags = (log::LOG_TIME | log::LOG_INTERNAL | log::LOG_HUMAN | log::LOG_NETWORK | log::LOG_HEXDUMP);
		return true;
	}
	return false;
}

static bool applyFlagLetter(int& flags, bool enable, char c)
{
	int bit;

	bit = 0;
	if (c == 't')
		bit = log::LOG_TIME;
	else if (c == 'i')
		bit = log::LOG_INTERNAL;
	else if (c == 'h')
		bit = log::LOG_HUMAN;
	else if (c == 'n')
		bit = log::LOG_NETWORK;
	else if (c == 'x')
		bit = log::LOG_HEXDUMP;
	else
		return false;

	if (enable)
		flags |= bit;
	else
		flags &= ~bit;
	return true;
}

static bool applyPlusMinus(const std::string& opt, int& flags)
{
	bool enable;
	size_t i;

	if (opt.size() < 2)
		return false;
	if (opt[0] != '+' && opt[0] != '-')
		return false;

	enable = (opt[0] == '+');
	i = 1;
	while (i < opt.size()) {
		if (!applyFlagLetter(flags, enable, opt[i]))
			return false;
		++i;
	}
	return true;
}

bool check_args(int argc, char **argv, std::string& password, int *port)
{
	bool enableColors;
	int flags;
	int p;
	int i;

	if (!port)
		return false;
	if (argc < 3) {
		printUsage(argv[0]);
		return false;
	}

	p = setPort(argv[1]);
	if (p < 0) {
		std::cerr << "Invalid port: " << argv[1] << std::endl;
		printUsage(argv[0]);
		return false;
	}

	*port = p;
	password = argv[2];

	enableColors = true;
	flags = (log::LOG_TIME | log::LOG_INTERNAL);

	i = 3;
	while (i < argc) {
		const std::string opt(argv[i]);

		if (opt == "--no-color")
			enableColors = false;
		else if (applyPreset(opt, flags)) {
		} else if (applyPlusMinus(opt, flags)) {
		} else {
			std::cerr << "Unknown option: " << opt << std::endl;
			printUsage(argv[0]);
			return false;
		}
		++i;
	}

	log::init(flags, enableColors);
	log::setEnabled(true);

	std::cout << "[server] start: logs=(";

	if (flags & log::LOG_TIME)
		std::cout << "time ";
	if (flags & log::LOG_INTERNAL)
		std::cout << "internal ";
	if (flags & log::LOG_HUMAN)
		std::cout << "human ";
	if (flags & log::LOG_NETWORK)
		std::cout << "network ";
	if (flags & log::LOG_HEXDUMP)
		std::cout << "hexdump ";

	if (flags == 0)
		std::cout << "none ";

	std::cout << ") colors=" << (enableColors ? "on" : "off") << std::endl;

	return true;
}
