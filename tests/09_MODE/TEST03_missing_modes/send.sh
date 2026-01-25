#!/bin/bash
CYAN='\033[0;36m'
NC='\033[0m'

echo -e ">>${CYAN}PASS irc${NC}" >&2
echo "PASS irc"
echo -e ">>${CYAN}NICK mode03${NC}" >&2
echo "NICK mode03"
echo -e ">>${CYAN}USER mode03 0 * :mode03${NC}" >&2
echo "USER mode03 0 * :mode03"
sleep 0.1
echo -e ">>${CYAN}MODE #public${NC}" >&2
echo "MODE #public"
