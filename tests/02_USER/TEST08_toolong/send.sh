#!/bin/bash
CYAN='\033[0;36m'
NC='\033[0m'

LONG_USER="botanirc_0123456789_0123456789_0123456789_0123456789_0123456789_0123456789_0123456789"

echo -e ">>${CYAN}PASS irc${NC}" >&2
echo "PASS irc"

echo -e ">>${CYAN}NICK userlong${NC}" >&2
echo "NICK userlong"

echo -e ">>${CYAN}USER ${LONG_USER} 0 * :Very long username${NC}" >&2
echo "USER ${LONG_USER} 0 * :Very long username"
