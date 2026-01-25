#!/bin/bash
CYAN='\033[0;36m'
NC='\033[0m'

echo -e ">>${CYAN}PASS irc${NC}" >&2
echo "PASS irc"
echo -e ">>${CYAN}NICK mode08${NC}" >&2
echo "NICK mode08"
echo -e ">>${CYAN}USER mode08 0 * :mode08${NC}" >&2
echo "USER mode08 0 * :mode08"
sleep 0.1
CHAN="#m_i_08"
echo -e ">>${CYAN}JOIN ${CHAN}${NC}" >&2
echo "JOIN ${CHAN}"
sleep 0.1
echo -e ">>${CYAN}MODE ${CHAN} +i${NC}" >&2
echo "MODE ${CHAN} +i"
