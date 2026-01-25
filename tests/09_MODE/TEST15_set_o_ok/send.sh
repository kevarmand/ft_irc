#!/bin/bash
CYAN='\033[0;36m'
NC='\033[0m'

echo -e ">>${CYAN}PASS irc${NC}" >&2
echo "PASS irc"
echo -e ">>${CYAN}NICK mode15${NC}" >&2
echo "NICK mode15"
echo -e ">>${CYAN}USER mode15 0 * :mode15${NC}" >&2
echo "USER mode15 0 * :mode15"
sleep 0.1
CHAN="#m_o_ok_15"
echo -e ">>${CYAN}JOIN ${CHAN}${NC}" >&2
echo "JOIN ${CHAN}"
sleep 0.1
echo -e ">>${CYAN}MODE ${CHAN} +o mode15${NC}" >&2
echo "MODE ${CHAN} +o mode15"
sleep 0.1
echo -e ">>${CYAN}MODE ${CHAN} -o mode15${NC}" >&2
echo "MODE ${CHAN} -o mode15"
