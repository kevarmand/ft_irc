#include <string>
#include <vector>

std::vector<std::string> parseCommand(const std::string &command)
{
	std::vector<std::string> args;
	std::string::size_type pos = 0;
	std::string::size_type space;

	if (command.empty())
		return args;

	// ignore prefix ":..."
	if (command[0] == ':') {
		space = command.find(' ');
		if (space == std::string::npos)
			return args;
		pos = space + 1;
	}

	while (pos < command.size()) {
		while (pos < command.size() && command[pos] == ' ')
			++pos;
		if (pos >= command.size())
			break;
		if (command[pos] == ':') {
			args.push_back(command.substr(pos + 1));
			break;
		}
		space = command.find(' ', pos);
		if (space == std::string::npos) {
			args.push_back(command.substr(pos));
			break;
		}
		args.push_back(command.substr(pos, space - pos));
		pos = space + 1;
	}
	return args;
}
