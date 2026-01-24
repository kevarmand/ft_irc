#!/bin/bash
CYAN='\033[0;36m'
NC='\033[0m'

echo -e ">>${CYAN}PASS irc${NC}" >&2
echo "PASS irc"
echo -e ">>${CYAN}NICK msg01${NC}" >&2
echo "NICK msg01"
echo -e ">>${CYAN}USER msg01 0 * :msg01${NC}" >&2
echo "USER msg01 0 * :msg01"

sleep 0.1

echo -e ">>${CYAN}PRIVMSG${NC}" >&2
echo "PRIVMSG"
