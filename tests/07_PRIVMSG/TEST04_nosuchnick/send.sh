#!/bin/bash
CYAN='\033[0;36m'
NC='\033[0m'

echo -e ">>${CYAN}PASS irc${NC}" >&2
echo "PASS irc"
echo -e ">>${CYAN}NICK msg04${NC}" >&2
echo "NICK msg04"
echo -e ">>${CYAN}USER msg04 0 * :msg04${NC}" >&2
echo "USER msg04 0 * :msg04"

sleep 0.1

echo -e ">>${CYAN}PRIVMSG GhostNick :hello${NC}" >&2
echo "PRIVMSG GhostNick :hello"
