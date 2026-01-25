#!/bin/bash
CYAN='\033[0;36m'
NC='\033[0m'

echo -e ">>${CYAN}PASS irc${NC}" >&2
echo "PASS irc"
echo -e ">>${CYAN}NICK kick06${NC}" >&2
echo "NICK kick06"
echo -e ">>${CYAN}USER kick06 0 * :kick06${NC}" >&2
echo "USER kick06 0 * :kick06"
sleep 0.1
echo -e ">>${CYAN}JOIN #public${NC}" >&2
echo "JOIN #public"
sleep 0.1
echo -e ">>${CYAN}KICK #public BotanIrc :nope${NC}" >&2
echo "KICK #public BotanIrc :nope"
