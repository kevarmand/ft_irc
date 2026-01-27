#include "checkArgs.hpp"
#include "log.hpp"
#include <cstdlib>
#include <iostream>
#include <sstream>

int	setPort(const std::string& portStr)
{
	int port;
	std::stringstream ss(portStr);

	ss >> port;
	if (ss.fail() || !ss.eof())
		return -1;
	if (port < 1 || port > 65535)
		return -1;
	return port;
}

static void	printUsage(const char *prog)
{
	std::cerr << "Usage: " << prog << " <port> <password> [options]\n";
	std::cerr << "Options:\n";
	std::cerr << "  --no-color          Disable ANSI colors\n";
	std::cerr << "  --time              Show timestamps\n";
	std::cerr << "  --logs              Enable human logs (=> IN / <= OUT)\n";
	std::cerr << "  --logs=full         Enable human + network + internal logs\n";
	std::cerr << "  --human             Enable human logs (=> IN / <= OUT)\n";
	std::cerr << "  --network           Enable network logs (SEND/RECV chunks)\n";
	std::cerr << "  --internal          Enable internal event logs (JOIN/PART/etc)\n";
}

static bool	isOption(const std::string& opt, const char* a)
{
	return opt == a;
}

bool	check_args(int argc, char **argv, std::string& password, int *port)
{
	bool enableColors;
	int flags;
	int p;

	if (!port)
		return false;
	if (argc < 3)
	{
		printUsage(argv[0]);
		return false;
	}

	p = setPort(argv[1]);
	if (p < 0)
	{
		std::cerr << "Invalid port: " << argv[1] << std::endl;
		printUsage(argv[0]);
		return false;
	}

	*port = p;
	password = argv[2];

	enableColors = true;
	flags = log::LOG_NONE;

	for (int i = 3; i < argc; ++i)
	{
		const std::string opt(argv[i]);

		if (isOption(opt, "--no-color"))
			enableColors = false;
		else if (isOption(opt, "--time"))
			flags |= log::LOG_TIME;
		else if (isOption(opt, "--logs"))
			flags |= log::LOG_HUMAN;
		else if (isOption(opt, "--logs=full"))
			flags |= (log::LOG_HUMAN | log::LOG_NETWORK | log::LOG_INTERNAL | log::LOG_TIME | log::LOG_HEXDUMP);
		else if (isOption(opt, "--human") || isOption(opt, "-h"))
			flags |= log::LOG_HUMAN;
		else if (isOption(opt, "--network"))
			flags |= log::LOG_NETWORK;
		else if (isOption(opt, "--internal"))
			flags |= log::LOG_INTERNAL;
		else
		{
			std::cerr << "Unknown option: " << opt << std::endl;
			printUsage(argv[0]);
			return false;
		}
	}

	log::init(flags, enableColors);
	log::setEnabled(true);
	return true;
}
