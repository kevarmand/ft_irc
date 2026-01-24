#!/bin/bash
CYAN='\033[0;36m'
NC='\033[0m'

echo -e ">>${CYAN}PASS irc${NC}" >&2
echo "PASS irc"
echo -e ">>${CYAN}NICK topic01${NC}" >&2
echo "NICK topic01"
echo -e ">>${CYAN}USER topic01 0 * :topic01${NC}" >&2
echo "USER topic01 0 * :topic01"

sleep 0.1

echo -e ">>${CYAN}TOPIC${NC}" >&2
echo "TOPIC"
