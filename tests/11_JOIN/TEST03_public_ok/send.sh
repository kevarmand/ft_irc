#!/bin/bash
CYAN='\033[0;36m'
NC='\033[0m'

echo -e ">>${CYAN}PASS irc${NC}" >&2
echo "PASS irc"
echo -e ">>${CYAN}NICK join03${NC}" >&2
echo "NICK join03"
echo -e ">>${CYAN}USER join03 0 * :join03${NC}" >&2
echo "USER join03 0 * :join03"

sleep 0.1

echo -e ">>${CYAN}JOIN #public${NC}" >&2
echo "JOIN #public"

sleep 0.1

echo -e ">>${CYAN}PING :OhYeahServer${NC}" >&2
echo "PING :OhYeahServer"
