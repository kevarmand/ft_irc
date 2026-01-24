#!/bin/bash
CYAN='\033[0;36m'
NC='\033[0m'

echo -e ">>${CYAN}PASS irc${NC}" >&2
echo "PASS irc"
echo -e ">>${CYAN}NICK topic02${NC}" >&2
echo "NICK topic02"
echo -e ">>${CYAN}USER topic02 0 * :topic02${NC}" >&2
echo "USER topic02 0 * :topic02"

sleep 0.1

echo -e ">>${CYAN}TOPIC #doesnotexist :hello${NC}" >&2
echo "TOPIC #doesnotexist :hello"
