#!/bin/bash
CYAN='\033[0;36m'
NC='\033[0m'

echo -e ">>${CYAN}PASS irc${NC}" >&2
echo "PASS irc"
echo -e ">>${CYAN}NICK mode09${NC}" >&2
echo "NICK mode09"
echo -e ">>${CYAN}USER mode09 0 * :mode09${NC}" >&2
echo "USER mode09 0 * :mode09"
sleep 0.1
CHAN="#m_t_09"
echo -e ">>${CYAN}JOIN ${CHAN}${NC}" >&2
echo "JOIN ${CHAN}"
sleep 0.1
echo -e ">>${CYAN}MODE ${CHAN} +t${NC}" >&2
echo "MODE ${CHAN} +t"
