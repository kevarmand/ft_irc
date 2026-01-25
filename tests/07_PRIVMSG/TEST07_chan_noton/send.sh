#!/bin/bash
CYAN='\033[0;36m'
NC='\033[0m'

# Précondition utile: seed.sh lancé (#public existe)

echo -e ">>${CYAN}PASS irc${NC}" >&2
echo "PASS irc"
echo -e ">>${CYAN}NICK msg07${NC}" >&2
echo "NICK msg07"
echo -e ">>${CYAN}USER msg07 0 * :msg07${NC}" >&2
echo "USER msg07 0 * :msg07"

sleep 0.1

echo -e ">>${CYAN}PRIVMSG #public :hello chan${NC}" >&2
echo "PRIVMSG #public :hello chan"
