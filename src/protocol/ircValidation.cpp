#include <string>
#include <cctype>

/* ====== validation ====== */

static bool	isNickSpecial(unsigned char c)
{
	return (c == '[' || c == ']' || c == '\\'
		|| c == '`' || c == '_'
		|| c == '^' || c == '{'
		|| c == '|' || c == '}');
}

static bool	isValidNickChar(unsigned char c)
{
	if (std::isalpha(c))
		return true;
	if (std::isdigit(c))
		return true;
	if (isNickSpecial(c))
		return true;
	if (c == '-')
		return true;
	return false;
}

bool	isValidNick(const std::string &name)
{
	size_t	i;

	if (name.size() < 1 || name.size() > 9)
		return false;

	if (!std::isalpha(static_cast<unsigned char>(name[0]))
		&& !isNickSpecial(static_cast<unsigned char>(name[0])))
		return false;

	for (i = 1; i < name.size(); ++i)
	{
		if (!isValidNickChar(static_cast<unsigned char>(name[i])))
			return false;
	}
	return true;
}

bool isValidUser(const std::string &name) {
	if (name.size() < 1 || name.size() > 20)
		return false;
	if (!std::isalpha(static_cast<unsigned char>(name[0])))
		return false;

	size_t i = 1;
	while (i < name.size()) {
		unsigned char c = static_cast<unsigned char>(name[i]);
		if (!(name[i] == '-' || name[i] == '_' || std::isalpha(c)))
			return false;
		++i;
	}
	return true;
}

bool isValidChannelName(const std::string &name) {
	if (name.size() < 2 || name.size() > 200)
		return false;
	if (name[0] != '#' && name[0] != '&')
		return false;

	size_t i = 1;
	while (i < name.size()) {
		unsigned char c = static_cast<unsigned char>(name[i]);
		if (!(name[i] == '-' || name[i] == '_' || std::isalnum(c)))
			return false;
		++i;
	}
	return true;
}

bool isValidChannelPassword(const std::string &name) {
	if (name.size() < 1 || name.size() > 50)
		return false;

	size_t i = 0;
	while (i < name.size()) {
		unsigned char c = static_cast<unsigned char>(name[i]);
		if (name[i] == '\0' || name[i] == ',' || name[i] == ':' || std::isspace(c))
			return false;
		++i;
	}
	return true;
}