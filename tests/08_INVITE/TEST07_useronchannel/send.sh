#!/bin/bash
CYAN='\033[0;36m'
NC='\033[0m'

echo -e ">>${CYAN}PASS irc${NC}" >&2
echo "PASS irc"
echo -e ">>${CYAN}NICK inv07${NC}" >&2
echo "NICK inv07"
echo -e ">>${CYAN}USER inv07 0 * :inv07${NC}" >&2
echo "USER inv07 0 * :inv07"
sleep 0.1
echo -e ">>${CYAN}JOIN #public${NC}" >&2
echo "JOIN #public"
sleep 0.1
echo -e ">>${CYAN}INVITE inv07 #public${NC}" >&2
echo "INVITE inv07 #public"
