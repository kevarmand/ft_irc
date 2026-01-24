#!/bin/bash
CYAN='\033[0;36m'
NC='\033[0m'

CHAN="#t_change_06"

echo -e ">>${CYAN}PASS irc${NC}" >&2
echo "PASS irc"
echo -e ">>${CYAN}NICK topic06${NC}" >&2
echo "NICK topic06"
echo -e ">>${CYAN}USER topic06 0 * :topic06${NC}" >&2
echo "USER topic06 0 * :topic06"

sleep 0.1

echo -e ">>${CYAN}JOIN ${CHAN}${NC}" >&2
echo "JOIN ${CHAN}"

sleep 0.1

echo -e ">>${CYAN}TOPIC ${CHAN} :first${NC}" >&2
echo "TOPIC ${CHAN} :first"

sleep 0.1

echo -e ">>${CYAN}TOPIC ${CHAN} :second${NC}" >&2
echo "TOPIC ${CHAN} :second"

sleep 0.1

echo -e ">>${CYAN}TOPIC ${CHAN}${NC}" >&2
echo "TOPIC ${CHAN}"
