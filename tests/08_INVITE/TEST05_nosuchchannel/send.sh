#!/bin/bash
CYAN='\033[0;36m'
NC='\033[0m'

echo -e ">>${CYAN}PASS irc${NC}" >&2
echo "PASS irc"
echo -e ">>${CYAN}NICK inv05${NC}" >&2
echo "NICK inv05"
echo -e ">>${CYAN}USER inv05 0 * :inv05${NC}" >&2
echo "USER inv05 0 * :inv05"
sleep 0.1
echo -e ">>${CYAN}INVITE BotanIrc #doesnotexist${NC}" >&2
echo "INVITE BotanIrc #doesnotexist"
