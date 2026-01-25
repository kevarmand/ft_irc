#!/bin/bash
CYAN='\033[0;36m'
NC='\033[0m'

echo -e ">>${CYAN}PASS irc${NC}" >&2
echo "PASS irc"
echo -e ">>${CYAN}NICK mode13${NC}" >&2
echo "NICK mode13"
echo -e ">>${CYAN}USER mode13 0 * :mode13${NC}" >&2
echo "USER mode13 0 * :mode13"
sleep 0.1
CHAN="#m_l_ok_13"
echo -e ">>${CYAN}JOIN ${CHAN}${NC}" >&2
echo "JOIN ${CHAN}"
sleep 0.1
echo -e ">>${CYAN}MODE ${CHAN} +l 2${NC}" >&2
echo "MODE ${CHAN} +l 2"
sleep 0.1
echo -e ">>${CYAN}MODE ${CHAN} -l${NC}" >&2
echo "MODE ${CHAN} -l"
