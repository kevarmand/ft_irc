#include "checkArgs.hpp"
#include "log.hpp"

int setPort(std::string const & portStr) {
	int port;
	std::stringstream portStream(portStr);
	portStream >> port;
	if (portStream.fail() || !portStream.eof()) {
		std::cerr << "Invalid port" << std::endl;
		return -1;
	}
	return port;
}

static void	printUsage(const char *prog)
{
	std::cerr << "Usage: " << prog << " <port> <password> [options]\n";
	std::cerr << "Options:\n";
	std::cerr << "  --no-color          Disable ANSI colors\n";
	std::cerr << "  --logs              Enable human logs (IN/OUT)\n";
	std::cerr << "  --logs=full         Enable human + network logs (IN/OUT + RECV/SEND)\n";
	std::cerr << "  --human             Enable human logs (IN/OUT)\n";
	std::cerr << "  --network           Enable network logs (RECV/SEND chunks)\n";
	std::cerr << "  --internal          Enable internal event logs (JOIN/PART/etc)\n";
	std::cerr << "  --snapshot          Enable periodic snapshot (default 30s)\n";
	std::cerr << "  --snapshot=<sec>    Enable snapshot with custom interval\n";
}

static bool	startsWith(const std::string& s, const std::string& prefix)
{
	if (s.size() < prefix.size())
		return false;
	return (s.compare(0, prefix.size(), prefix) == 0);
}

bool	check_args(int argc, char **argv, std::string& password, int *port)
{
	bool		enableColors;
	int			flags;
	int			p;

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

		if (opt == "--no-color")
			enableColors = false;
		else if (opt == "--logs")
			flags |= log::LOG_HUMAN;
		else if (opt == "--logs=full")
			flags |= (log::LOG_HUMAN | log::LOG_NETWORK);
		else if (opt == "--human" || opt == "-h")
			flags |= log::LOG_HUMAN;
		else if (opt == "--network")
			flags |= log::LOG_NETWORK;
		else if (opt == "--internal")
			flags |= log::LOG_INTERNAL;
		else if (opt == "--snapshot")
			flags |= log::LOG_SNAPSHOT;
		else if (startsWith(opt, "--snapshot="))
		{
			const std::string val = opt.substr(std::string("--snapshot=").size());
			int sec = 0;

			if (val.empty())
			{
				std::cerr << "Invalid option: " << opt << std::endl;
				printUsage(argv[0]);
				return false;
			}
			for (size_t k = 0; k < val.size(); ++k)
			{
				if (val[k] < '0' || val[k] > '9')
				{
					std::cerr << "Invalid snapshot interval: " << val << std::endl;
					printUsage(argv[0]);
					return false;
				}
				sec = sec * 10 + (val[k] - '0');
				if (sec > 3600)
					break;
			}
			if (sec < 1)
			{
				std::cerr << "Invalid snapshot interval: " << val << std::endl;
				printUsage(argv[0]);
				return false;
			}
			flags |= log::LOG_SNAPSHOT;
			log::setSnapshotIntervalSeconds(sec);
		}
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
