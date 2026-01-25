#!/bin/bash
CYAN='\033[0;36m'
NC='\033[0m'

echo -e ">>${CYAN}PASS irc${NC}" >&2
echo "PASS irc"
echo -e ">>${CYAN}NICK mode05${NC}" >&2
echo "NICK mode05"
echo -e ">>${CYAN}USER mode05 0 * :mode05${NC}" >&2
echo "USER mode05 0 * :mode05"
sleep 0.1
echo -e ">>${CYAN}MODE #public +i${NC}" >&2
echo "MODE #public +i"
