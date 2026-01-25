#!/bin/bash
CYAN='\033[0;36m'
NC='\033[0m'

echo -e ">>${CYAN}PASS irc${NC}" >&2
echo "PASS irc"
echo -e ">>${CYAN}NICK msg02${NC}" >&2
echo "NICK msg02"
echo -e ">>${CYAN}USER msg02 0 * :msg02${NC}" >&2
echo "USER msg02 0 * :msg02"

sleep 0.1

echo -e ">>${CYAN}PRIVMSG BotanIrc${NC}" >&2
echo "PRIVMSG BotanIrc"
