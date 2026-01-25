#!/bin/bash
CYAN='\033[0;36m'
NC='\033[0m'

echo -e ">>${CYAN}PASS irc${NC}" >&2
echo "PASS irc"
echo -e ">>${CYAN}NICK kick07${NC}" >&2
echo "NICK kick07"
echo -e ">>${CYAN}USER kick07 0 * :kick07${NC}" >&2
echo "USER kick07 0 * :kick07"
sleep 0.1
CHAN="#kick_sandbox_07"
echo -e ">>${CYAN}JOIN ${CHAN}${NC}" >&2
echo "JOIN ${CHAN}"
sleep 0.1
echo -e ">>${CYAN}KICK ${CHAN} BotanIrc :not in channel${NC}" >&2
echo "KICK ${CHAN} BotanIrc :not in channel"
