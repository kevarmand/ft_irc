#!/bin/bash
CYAN='\033[0;36m'
NC='\033[0m'

echo -e ">>${CYAN}PASS irc${NC}" >&2
echo "PASS irc"
echo -e ">>${CYAN}NICK kick02${NC}" >&2
echo "NICK kick02"
echo -e ">>${CYAN}USER kick02 0 * :kick02${NC}" >&2
echo "USER kick02 0 * :kick02"
sleep 0.1
echo -e ">>${CYAN}KICK${NC}" >&2
echo "KICK"
