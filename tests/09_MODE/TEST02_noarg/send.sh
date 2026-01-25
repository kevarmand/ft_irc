#!/bin/bash
CYAN='\033[0;36m'
NC='\033[0m'

echo -e ">>${CYAN}PASS irc${NC}" >&2
echo "PASS irc"
echo -e ">>${CYAN}NICK mode02${NC}" >&2
echo "NICK mode02"
echo -e ">>${CYAN}USER mode02 0 * :mode02${NC}" >&2
echo "USER mode02 0 * :mode02"
sleep 0.1
echo -e ">>${CYAN}MODE${NC}" >&2
echo "MODE"
