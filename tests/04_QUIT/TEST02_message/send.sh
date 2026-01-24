#!/bin/bash
CYAN='\033[0;36m'
NC='\033[0m'

echo -e ">>${CYAN}PASS irc${NC}" >&2
echo "PASS irc"
echo -e ">>${CYAN}NICK quit02${NC}" >&2
echo "NICK quit02"
echo -e ">>${CYAN}USER quit02 0 * :quit02${NC}" >&2
echo "USER quit02 0 * :quit02"

sleep 0.1

echo -e ">>${CYAN}QUIT :bye bye${NC}" >&2
echo "QUIT :bye bye"

sleep 0.1

echo -e ">>${CYAN}PING :OhYeahServer${NC}" >&2
echo "PING :OhYeahServer"
