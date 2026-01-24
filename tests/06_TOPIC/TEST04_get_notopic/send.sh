#!/bin/bash
CYAN='\033[0;36m'
NC='\033[0m'

CHAN="#t_notopic_04"

echo -e ">>${CYAN}PASS irc${NC}" >&2
echo "PASS irc"
echo -e ">>${CYAN}NICK topic04${NC}" >&2
echo "NICK topic04"
echo -e ">>${CYAN}USER topic04 0 * :topic04${NC}" >&2
echo "USER topic04 0 * :topic04"

sleep 0.1

echo -e ">>${CYAN}JOIN ${CHAN}${NC}" >&2
echo "JOIN ${CHAN}"

sleep 0.1

echo -e ">>${CYAN}TOPIC ${CHAN}${NC}" >&2
echo "TOPIC ${CHAN}"
