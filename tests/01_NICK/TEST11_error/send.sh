#!/bin/bash
CYAN='\033[0;36m'
NC='\033[0m'

echo -e ">>${CYAN}PASS irc${NC}" >&2
echo "PASS irc"
echo -e ">>${CYAN}NICK userA${NC}" >&2
echo "NICK userA"
echo -e ">>${CYAN}USER u 0 * :u${NC}" >&2
echo "USER u 0 * :u"

sleep 0.1

echo -e ">>${CYAN}NICK BotanIrc${NC}" >&2
echo "NICK BotanIrc"
