#!/bin/bash
CYAN='\033[0;36m'
NC='\033[0m'

echo -e ">>${CYAN}PASS irc${NC}" >&2
echo "PASS irc"
echo -e ">>${CYAN}NICK mode12${NC}" >&2
echo "NICK mode12"
echo -e ">>${CYAN}USER mode12 0 * :mode12${NC}" >&2
echo "USER mode12 0 * :mode12"
sleep 0.1
CHAN="#m_l_12"
echo -e ">>${CYAN}JOIN ${CHAN}${NC}" >&2
echo "JOIN ${CHAN}"
sleep 0.1
echo -e ">>${CYAN}MODE ${CHAN} +l${NC}" >&2
echo "MODE ${CHAN} +l"
