#!/bin/bash
CYAN='\033[0;36m'
NC='\033[0m'

echo -e ">>${CYAN}PASS irc${NC}" >&2
echo "PASS irc"
echo -e ">>${CYAN}NICK mode14${NC}" >&2
echo "NICK mode14"
echo -e ">>${CYAN}USER mode14 0 * :mode14${NC}" >&2
echo "USER mode14 0 * :mode14"
sleep 0.1
CHAN="#m_o_14"
echo -e ">>${CYAN}JOIN ${CHAN}${NC}" >&2
echo "JOIN ${CHAN}"
sleep 0.1
echo -e ">>${CYAN}MODE ${CHAN} +o${NC}" >&2
echo "MODE ${CHAN} +o"
