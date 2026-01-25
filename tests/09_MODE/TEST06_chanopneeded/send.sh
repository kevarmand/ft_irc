#!/bin/bash
CYAN='\033[0;36m'
NC='\033[0m'

echo -e ">>${CYAN}PASS irc${NC}" >&2
echo "PASS irc"
echo -e ">>${CYAN}NICK mode06${NC}" >&2
echo "NICK mode06"
echo -e ">>${CYAN}USER mode06 0 * :mode06${NC}" >&2
echo "USER mode06 0 * :mode06"
sleep 0.1
echo -e ">>${CYAN}JOIN #public${NC}" >&2
echo "JOIN #public"
sleep 0.1
echo -e ">>${CYAN}MODE #public +i${NC}" >&2
echo "MODE #public +i"
