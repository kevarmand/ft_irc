#!/bin/bash
CYAN='\033[0;36m'
NC='\033[0m'

echo -e ">>${CYAN}PASS irc${NC}" >&2
echo "PASS irc"
echo -e ">>${CYAN}NICK inv06${NC}" >&2
echo "NICK inv06"
echo -e ">>${CYAN}USER inv06 0 * :inv06${NC}" >&2
echo "USER inv06 0 * :inv06"
sleep 0.1
echo -e ">>${CYAN}INVITE BotanIrc #public${NC}" >&2
echo "INVITE BotanIrc #public"
