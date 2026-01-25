#!/bin/bash
CYAN='\033[0;36m'
NC='\033[0m'

echo -e ">>${CYAN}PASS irc${NC}" >&2
echo "PASS irc"
echo -e ">>${CYAN}NICK join04${NC}" >&2
echo "NICK join04"
echo -e ">>${CYAN}USER join04 0 * :join04${NC}" >&2
echo "USER join04 0 * :join04"

sleep 0.1

echo -e ">>${CYAN}JOIN #invite${NC}" >&2
echo "JOIN #invite"

sleep 0.1

echo -e ">>${CYAN}PING :OhYeahServer${NC}" >&2
echo "PING :OhYeahServer"
