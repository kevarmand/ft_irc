#!/bin/bash
CYAN='\033[0;36m'
NC='\033[0m'

echo -e ">>${CYAN}PASS irc${NC}" >&2
echo "PASS irc"
echo -e ">>${CYAN}NICK join06${NC}" >&2
echo "NICK join06"
echo -e ">>${CYAN}USER join06 0 * :join06${NC}" >&2
echo "USER join06 0 * :join06"

sleep 0.1

echo -e ">>${CYAN}JOIN #limited${NC}" >&2
echo "JOIN #limited"

sleep 0.1

echo -e ">>${CYAN}PING :OhYeahServer${NC}" >&2
echo "PING :OhYeahServer"
