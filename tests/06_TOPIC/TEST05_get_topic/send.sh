#!/bin/bash
CYAN='\033[0;36m'
NC='\033[0m'

CHAN="#t_topic_05"

echo -e ">>${CYAN}PASS irc${NC}" >&2
echo "PASS irc"
echo -e ">>${CYAN}NICK topic05${NC}" >&2
echo "NICK topic05"
echo -e ">>${CYAN}USER topic05 0 * :topic05${NC}" >&2
echo "USER topic05 0 * :topic05"

sleep 0.1

echo -e ">>${CYAN}JOIN ${CHAN}${NC}" >&2
echo "JOIN ${CHAN}"

sleep 0.1

echo -e ">>${CYAN}TOPIC ${CHAN} :first topic${NC}" >&2
echo "TOPIC ${CHAN} :first topic"

sleep 0.1

echo -e ">>${CYAN}TOPIC ${CHAN}${NC}" >&2
echo "TOPIC ${CHAN}"
