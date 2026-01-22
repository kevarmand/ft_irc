#!/bin/bash
CYAN='\033[0;36m'
NC='\033[0m'

echo -e ">>${CYAN}PASS irc${NC}" >&2
echo "PASS irc"

echo -e ">>${CYAN}NICK userafter${NC}" >&2
echo "NICK userafter"

echo -e ">>${CYAN}USER userafter 0 * :First USER${NC}" >&2
echo "USER userafter 0 * :First USER"

sleep 0.1

echo -e ">>${CYAN}USER other 0 * :Second USER after register${NC}" >&2
echo "USER other 0 * :Second USER after register"
