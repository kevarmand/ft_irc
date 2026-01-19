#include <cctype>
#include <limits>
#include <string>

/* ====== misc ====== */

int returnIntValue(const std::string &str) {
	if (str.empty())
		return -1;

	unsigned long value = 0;
	size_t i = 0;

	if (str[0] == '+')
		i++;

	if (i >= str.size())
		return -1;

	while (i < str.size()) {
		unsigned char c = static_cast<unsigned char>(str[i]);
		if (!std::isdigit(c))
			return -1;

		value = value * 10 + (str[i] - '0');
		if (value > (unsigned long)std::numeric_limits<int>::max())
			return -1;

		++i;
	}
	return static_cast<int>(value);
}
