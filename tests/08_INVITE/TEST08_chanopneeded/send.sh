#!/bin/bash
CYAN='\033[0;36m'
NC='\033[0m'

CHAN="#invlock_08"
echo -e ">>${CYAN}PASS irc${NC}" >&2
echo "PASS irc"
echo -e ">>${CYAN}NICK inv08${NC}" >&2
echo "NICK inv08"
echo -e ">>${CYAN}USER inv08 0 * :inv08${NC}" >&2
echo "USER inv08 0 * :inv08"
sleep 0.1
echo -e ">>${CYAN}JOIN ${CHAN}${NC}" >&2
echo "JOIN ${CHAN}"
sleep 0.1
echo -e ">>${CYAN}MODE ${CHAN} +i${NC}" >&2
echo "MODE ${CHAN} +i"
sleep 0.1
echo -e ">>${CYAN}MODE ${CHAN} -o inv08${NC}" >&2
echo "MODE ${CHAN} -o inv08"
sleep 0.1
echo -e ">>${CYAN}INVITE BotanIrc ${CHAN}${NC}" >&2
echo "INVITE BotanIrc ${CHAN}"
