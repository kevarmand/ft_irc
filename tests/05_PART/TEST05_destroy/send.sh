#!/bin/bash
CYAN='\033[0;36m'
NC='\033[0m'

CHAN="#tmpdestroy_part05"

echo -e ">>${CYAN}PASS irc${NC}" >&2
echo "PASS irc"
echo -e ">>${CYAN}NICK part05${NC}" >&2
echo "NICK part05"
echo -e ">>${CYAN}USER part05 0 * :part05${NC}" >&2
echo "USER part05 0 * :part05"

sleep 0.1

echo -e ">>${CYAN}JOIN ${CHAN}${NC}" >&2
echo "JOIN ${CHAN}"

sleep 0.1

echo -e ">>${CYAN}PART ${CHAN}${NC}" >&2
echo "PART ${CHAN}"

sleep 0.1

echo -e ">>${CYAN}PING :OhYeahServer${NC}" >&2
echo "PING :OhYeahServer"
