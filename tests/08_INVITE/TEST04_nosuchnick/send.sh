#!/bin/bash
CYAN='\033[0;36m'
NC='\033[0m'

echo -e ">>${CYAN}PASS irc${NC}" >&2
echo "PASS irc"
echo -e ">>${CYAN}NICK inv04${NC}" >&2
echo "NICK inv04"
echo -e ">>${CYAN}USER inv04 0 * :inv04${NC}" >&2
echo "USER inv04 0 * :inv04"
sleep 0.1
echo -e ">>${CYAN}INVITE NoSuchNick #public${NC}" >&2
echo "INVITE NoSuchNick #public"
