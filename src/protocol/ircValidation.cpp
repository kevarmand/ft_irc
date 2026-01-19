#include <string>
#include <cctype>

/* ====== validation ====== */

bool isValidNick(const std::string &name) {
	if (name.size() < 1 || name.size() > 9)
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