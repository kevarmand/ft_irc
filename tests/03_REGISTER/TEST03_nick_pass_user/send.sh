#!/bin/bash
CYAN='\033[0;36m'
NC='\033[0m'

echo -e ">>${CYAN}NICK reg03${NC}" >&2
echo "NICK reg03"
echo -e ">>${CYAN}PASS irc${NC}" >&2
echo "PASS irc"
echo -e ">>${CYAN}USER reg03 0 * :reg03${NC}" >&2
echo "USER reg03 0 * :reg03"
