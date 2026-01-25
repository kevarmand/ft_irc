#!/bin/bash
CYAN='\033[0;36m'
NC='\033[0m'

echo -e ">>${CYAN}PASS irc${NC}" >&2
echo "PASS irc"
echo -e ">>${CYAN}NICK mode11${NC}" >&2
echo "NICK mode11"
echo -e ">>${CYAN}USER mode11 0 * :mode11${NC}" >&2
echo "USER mode11 0 * :mode11"
sleep 0.1
CHAN="#m_k_ok_11"
echo -e ">>${CYAN}JOIN ${CHAN}${NC}" >&2
echo "JOIN ${CHAN}"
sleep 0.1
echo -e ">>${CYAN}MODE ${CHAN} +k key123${NC}" >&2
echo "MODE ${CHAN} +k key123"
sleep 0.1
echo -e ">>${CYAN}MODE ${CHAN} -k${NC}" >&2
echo "MODE ${CHAN} -k"
