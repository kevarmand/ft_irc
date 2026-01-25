#!/bin/bash
CYAN='\033[0;36m'
NC='\033[0m'

echo -e ">>${CYAN}PASS irc${NC}" >&2
echo "PASS irc"
echo -e ">>${CYAN}NICK join05${NC}" >&2
echo "NICK join05"
echo -e ">>${CYAN}USER join05 0 * :join05${NC}" >&2
echo "USER join05 0 * :join05"

sleep 0.1

echo -e ">>${CYAN}JOIN #keyed${NC}" >&2
echo "JOIN #keyed"

sleep 0.1

echo -e ">>${CYAN}JOIN #keyed wrong${NC}" >&2
echo "JOIN #keyed wrong"

sleep 0.1

echo -e ">>${CYAN}JOIN #keyed key123${NC}" >&2
echo "JOIN #keyed key123"

sleep 0.1

echo -e ">>${CYAN}PING :OhYeahServer${NC}" >&2
echo "PING :OhYeahServer"
