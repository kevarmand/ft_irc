#!/bin/bash
CYAN='\033[0;36m'
NC='\033[0m'

echo -e ">>${CYAN}PASS irc${NC}" >&2
echo "PASS irc"
echo -e ">>${CYAN}NICK kick08${NC}" >&2
echo "NICK kick08"
echo -e ">>${CYAN}USER kick08 0 * :kick08${NC}" >&2
echo "USER kick08 0 * :kick08"
sleep 0.1
CHAN="#kick_sandbox_08"
echo -e ">>${CYAN}JOIN ${CHAN}${NC}" >&2
echo "JOIN ${CHAN}"
sleep 0.1
echo -e ">>${CYAN}KICK ${CHAN} NoSuchNick :nope${NC}" >&2
echo "KICK ${CHAN} NoSuchNick :nope"
