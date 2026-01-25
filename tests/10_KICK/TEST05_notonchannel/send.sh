#!/bin/bash
CYAN='\033[0;36m'
NC='\033[0m'

echo -e ">>${CYAN}PASS irc${NC}" >&2
echo "PASS irc"
echo -e ">>${CYAN}NICK kick05${NC}" >&2
echo "NICK kick05"
echo -e ">>${CYAN}USER kick05 0 * :kick05${NC}" >&2
echo "USER kick05 0 * :kick05"
sleep 0.1
echo -e ">>${CYAN}KICK #public BotanIrc${NC}" >&2
echo "KICK #public BotanIrc"
