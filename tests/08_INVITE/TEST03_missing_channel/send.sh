#!/bin/bash
CYAN='\033[0;36m'
NC='\033[0m'

echo -e ">>${CYAN}PASS irc${NC}" >&2
echo "PASS irc"
echo -e ">>${CYAN}NICK inv03${NC}" >&2
echo "NICK inv03"
echo -e ">>${CYAN}USER inv03 0 * :inv03${NC}" >&2
echo "USER inv03 0 * :inv03"
sleep 0.1
echo -e ">>${CYAN}INVITE BotanIrc${NC}" >&2
echo "INVITE BotanIrc"
