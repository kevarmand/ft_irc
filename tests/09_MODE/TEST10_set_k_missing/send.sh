#!/bin/bash
CYAN='\033[0;36m'
NC='\033[0m'

echo -e ">>${CYAN}PASS irc${NC}" >&2
echo "PASS irc"
echo -e ">>${CYAN}NICK mode10${NC}" >&2
echo "NICK mode10"
echo -e ">>${CYAN}USER mode10 0 * :mode10${NC}" >&2
echo "USER mode10 0 * :mode10"
sleep 0.1
CHAN="#m_k_10"
echo -e ">>${CYAN}JOIN ${CHAN}${NC}" >&2
echo "JOIN ${CHAN}"
sleep 0.1
echo -e ">>${CYAN}MODE ${CHAN} +k${NC}" >&2
echo "MODE ${CHAN} +k"
