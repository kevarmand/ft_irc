#!/bin/bash
CYAN='\033[0;36m'
NC='\033[0m'

echo -e ">>${CYAN}PASS irc${NC}" >&2
echo "PASS irc"
echo -e ">>${CYAN}USER reg02 0 * :reg02${NC}" >&2
echo "USER reg02 0 * :reg02"
echo -e ">>${CYAN}NICK reg02${NC}" >&2
echo "NICK reg02"
