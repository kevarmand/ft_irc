#!/bin/bash
CYAN='\033[0;36m'
NC='\033[0m'

echo -e ">>${CYAN}PASS irc${NC}" >&2
echo "PASS irc"
echo -e ">>${CYAN}NICK quit04${NC}" >&2
echo "NICK quit04"
echo -e ">>${CYAN}USER quit04 0 * :quit04${NC}" >&2
echo "USER quit04 0 * :quit04"

sleep 0.1

echo -e ">>${CYAN}QUIT${NC}" >&2
echo "QUIT"

sleep 0.1

echo -e ">>${CYAN}QUIT${NC}" >&2
echo "QUIT"

sleep 0.1

echo -e ">>${CYAN}PING :OhYeahServer${NC}" >&2
echo "PING :OhYeahServer"
