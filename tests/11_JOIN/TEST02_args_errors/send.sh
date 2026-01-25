#!/bin/bash
CYAN='\033[0;36m'
NC='\033[0m'

echo -e ">>${CYAN}PASS irc${NC}" >&2
echo "PASS irc"
echo -e ">>${CYAN}NICK join02${NC}" >&2
echo "NICK join02"
echo -e ">>${CYAN}USER join02 0 * :join02${NC}" >&2
echo "USER join02 0 * :join02"

sleep 0.1

echo -e ">>${CYAN}JOIN${NC}" >&2
echo "JOIN"

sleep 0.1

echo -e ">>${CYAN}JOIN public${NC}" >&2
echo "JOIN public"

sleep 0.1

echo -e ">>${CYAN}JOIN #doesnotexist${NC}" >&2
echo "JOIN #doesnotexist"
