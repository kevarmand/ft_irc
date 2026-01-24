#!/bin/bash
CYAN='\033[0;36m'
NC='\033[0m'

echo -e ">>${CYAN}PASS irc${NC}" >&2
echo "PASS irc"
echo -e ">>${CYAN}NICK part02${NC}" >&2
echo "NICK part02"
echo -e ">>${CYAN}USER part02 0 * :part02${NC}" >&2
echo "USER part02 0 * :part02"

sleep 0.1

echo -e ">>${CYAN}PART #doesnotexist${NC}" >&2
echo "PART #doesnotexist"

sleep 0.1

echo -e ">>${CYAN}PING :OhYeahServer${NC}" >&2
echo "PING :OhYeahServer"
