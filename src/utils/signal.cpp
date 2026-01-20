#include <signal.h>

static volatile sig_atomic_t g_stop = 0;

static void onStopSignal(int signo) {
	(void)signo;
	g_stop = 1;
}

bool stopRequested(void) {
	return (g_stop != 0);
}

bool installServerSignals(void) {
	if (signal(SIGPIPE, SIG_IGN) == SIG_ERR)
		return false;
	if (signal(SIGINT, onStopSignal) == SIG_ERR)
		return false;
	if (signal(SIGTERM, onStopSignal) == SIG_ERR)
		return false;
	if (signal(SIGQUIT, onStopSignal) == SIG_ERR)
		return false;
	return true;
}

