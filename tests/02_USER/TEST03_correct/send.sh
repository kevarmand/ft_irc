#!/bin/bash
CYAN='\033[0;36m'
NC='\033[0m'

echo -e ">>${CYAN}PASS irc${NC}" >&2
echo "PASS irc"

echo -e ">>${CYAN}NICK userok${NC}" >&2
echo "NICK userok"

echo -e ">>${CYAN}USER userok 0 * :Regular user${NC}" >&2
echo "USER userok 0 * :Regular user"
