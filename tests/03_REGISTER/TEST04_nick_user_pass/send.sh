#!/bin/bash
CYAN='\033[0;36m'
NC='\033[0m'

echo -e ">>${CYAN}NICK reg04${NC}" >&2
echo "NICK reg04"
echo -e ">>${CYAN}USER reg04 0 * :reg04${NC}" >&2
echo "USER reg04 0 * :reg04"
echo -e ">>${CYAN}PASS irc${NC}" >&2
echo "PASS irc"
