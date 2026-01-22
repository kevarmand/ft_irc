#!/bin/bash
CYAN='\033[0;36m'
NC='\033[0m'

echo -e ">>${CYAN}PASS irc${NC}" >&2
echo "PASS irc"
echo -e ">>${CYAN}NICK reg01${NC}" >&2
echo "NICK reg01"
echo -e ">>${CYAN}USER reg01 0 * :reg01${NC}" >&2
echo "USER reg01 0 * :reg01"
