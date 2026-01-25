#!/bin/bash
CYAN='\033[0;36m'
NC='\033[0m'

echo -e ">>${CYAN}PASS irc${NC}" >&2
echo "PASS irc"
echo -e ">>${CYAN}NICK inv02${NC}" >&2
echo "NICK inv02"
echo -e ">>${CYAN}USER inv02 0 * :inv02${NC}" >&2
echo "USER inv02 0 * :inv02"
sleep 0.1
echo -e ">>${CYAN}INVITE${NC}" >&2
echo "INVITE"
