#!/bin/bash
CYAN='\033[0;36m'
NC='\033[0m'

# Précondition utile: seed.sh lancé (#public existe)

echo -e ">>${CYAN}PASS irc${NC}" >&2
echo "PASS irc"
echo -e ">>${CYAN}NICK topic03${NC}" >&2
echo "NICK topic03"
echo -e ">>${CYAN}USER topic03 0 * :topic03${NC}" >&2
echo "USER topic03 0 * :topic03"

sleep 0.1

echo -e ">>${CYAN}TOPIC #public :hello${NC}" >&2
echo "TOPIC #public :hello"
