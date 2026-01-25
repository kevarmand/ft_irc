#!/bin/bash
CYAN='\033[0;36m'
NC='\033[0m'

echo -e ">>${CYAN}PASS irc${NC}" >&2
echo "PASS irc"
echo -e ">>${CYAN}NICK kick04${NC}" >&2
echo "NICK kick04"
echo -e ">>${CYAN}USER kick04 0 * :kick04${NC}" >&2
echo "USER kick04 0 * :kick04"
sleep 0.1
echo -e ">>${CYAN}KICK #doesnotexist BotanIrc${NC}" >&2
echo "KICK #doesnotexist BotanIrc"
