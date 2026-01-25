#!/bin/bash
CYAN='\033[0;36m'
NC='\033[0m'

CHAN="#inv_ok_09"
echo -e ">>${CYAN}PASS irc${NC}" >&2
echo "PASS irc"
echo -e ">>${CYAN}NICK inv09${NC}" >&2
echo "NICK inv09"
echo -e ">>${CYAN}USER inv09 0 * :inv09${NC}" >&2
echo "USER inv09 0 * :inv09"
sleep 0.1
echo -e ">>${CYAN}JOIN ${CHAN}${NC}" >&2
echo "JOIN ${CHAN}"
sleep 0.1
echo -e ">>${CYAN}INVITE BotanIrc ${CHAN}${NC}" >&2
echo "INVITE BotanIrc ${CHAN}"
