#!/bin/bash
CYAN='\033[0;36m'
NC='\033[0m'

echo -e ">>${CYAN}PASS irc${NC}" >&2
echo "PASS irc"
echo -e ">>${CYAN}NICK mode04${NC}" >&2
echo "NICK mode04"
echo -e ">>${CYAN}USER mode04 0 * :mode04${NC}" >&2
echo "USER mode04 0 * :mode04"
sleep 0.1
echo -e ">>${CYAN}MODE #doesnotexist +i${NC}" >&2
echo "MODE #doesnotexist +i"
