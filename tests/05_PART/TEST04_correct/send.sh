#!/bin/bash
CYAN='\033[0;36m'
NC='\033[0m'

# Précondition utile: seed.sh lancé (BotanIrc dans #public)

echo -e ">>${CYAN}PASS irc${NC}" >&2
echo "PASS irc"
echo -e ">>${CYAN}NICK part04${NC}" >&2
echo "NICK part04"
echo -e ">>${CYAN}USER part04 0 * :part04${NC}" >&2
echo "USER part04 0 * :part04"

sleep 0.1

echo -e ">>${CYAN}JOIN #public${NC}" >&2
echo "JOIN #public"

sleep 0.1

echo -e ">>${CYAN}PART #public${NC}" >&2
echo "PART #public"

sleep 0.1

echo -e ">>${CYAN}PING :OhYeahServer${NC}" >&2
echo "PING :OhYeahServer"
