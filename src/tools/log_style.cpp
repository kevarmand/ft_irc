// ===== FILE: src/tools/log_style.cpp =====
#include "log.hpp"

namespace log {

	static bool g_colorsEnabled = true;

	void setColors(bool enabled) { g_colorsEnabled = enabled; }
	bool colors(void) { return g_colorsEnabled; }

	static const char* ansiOrEmpty(const char* s)
	{
		if (!g_colorsEnabled)
			return "";
		return s;
	}

	const char* reset(void) { return ansiOrEmpty("\033[0m"); }

	const char* timeStyle(void) { return ansiOrEmpty("\033[90m"); }

	const char* inTagStyle(void) { return ansiOrEmpty("\033[1;34m"); }
	//en jaune pour les reponse rpl
	const char* rplTagStyle(void) { return ansiOrEmpty("\033[1;93m"); }
	const char* outTagStyle(void) { return ansiOrEmpty("\033[1;33m"); }

	const char* payloadStyle(void) { return ansiOrEmpty("\033[37m"); }
	const char* errTagStyle(void) { return ansiOrEmpty("\033[31m"); }

	const char* grayStyle(void) { return ansiOrEmpty("\033[90m"); }

	const char* stateNewStyle(void) { return ansiOrEmpty("\033[31m"); }
	const char* stateAuthStyle(void) { return ansiOrEmpty("\033[33m"); }
	const char* stateRegStyle(void) { return ansiOrEmpty("\033[32m"); }
	const char* stateUnknownStyle(void) { return ansiOrEmpty("\033[90m"); }

	const char* bannerLoopStyle(void) { return ansiOrEmpty("\033[35m"); }
	const char* bannerRecvStyle(void) { return ansiOrEmpty("\033[33m"); }
	const char* bannerProcessStyle(void) { return ansiOrEmpty("\033[32m"); }
	const char* bannerSendStyle(void) { return ansiOrEmpty("\033[36m"); }

	const char* fdStyle(void) {return ansiOrEmpty("\033[38;5;208m"); }
	const char* boldStyle(void) { return ansiOrEmpty("\033[1m"); }
	const char* dimStyle(void) { return ansiOrEmpty("\033[2m"); }
	const char* underlineStyle(void) { return ansiOrEmpty("\033[4m"); }

	const char* chanStyle(void) { return ansiOrEmpty("\033[36m"); }
	const char* modeStyle(void) { return ansiOrEmpty("\033[90m"); }

}
