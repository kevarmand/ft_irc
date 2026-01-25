#!/bin/bash
CYAN='\033[0;36m'
NC='\033[0m'

echo -e ">>${CYAN}PASS irc${NC}" >&2
echo "PASS irc"
echo -e ">>${CYAN}NICK msg05${NC}" >&2
echo "NICK msg05"
echo -e ">>${CYAN}USER msg05 0 * :msg05${NC}" >&2
echo "USER msg05 0 * :msg05"

sleep 0.1

echo -e ">>${CYAN}PRIVMSG #doesnotexist :hello${NC}" >&2
echo "PRIVMSG #doesnotexist :hello"
