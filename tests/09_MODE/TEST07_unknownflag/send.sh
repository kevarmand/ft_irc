#!/bin/bash
CYAN='\033[0;36m'
NC='\033[0m'

echo -e ">>${CYAN}PASS irc${NC}" >&2
echo "PASS irc"
echo -e ">>${CYAN}NICK mode07${NC}" >&2
echo "NICK mode07"
echo -e ">>${CYAN}USER mode07 0 * :mode07${NC}" >&2
echo "USER mode07 0 * :mode07"
sleep 0.1
CHAN="#m_unknown_07"
echo -e ">>${CYAN}JOIN ${CHAN}${NC}" >&2
echo "JOIN ${CHAN}"
sleep 0.1
echo -e ">>${CYAN}MODE ${CHAN} +z${NC}" >&2
echo "MODE ${CHAN} +z"
