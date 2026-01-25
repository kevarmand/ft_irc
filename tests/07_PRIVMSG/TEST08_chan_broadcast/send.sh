#!/bin/bash
CYAN='\033[0;36m'
NC='\033[0m'

# Précondition utile: seed.sh lancé (BotanIrc dans #public)

echo -e ">>${CYAN}PASS irc${NC}" >&2
echo "PASS irc"
echo -e ">>${CYAN}NICK msg08${NC}" >&2
echo "NICK msg08"
echo -e ">>${CYAN}USER msg08 0 * :msg08${NC}" >&2
echo "USER msg08 0 * :msg08"

sleep 0.1

echo -e ">>${CYAN}JOIN #public${NC}" >&2
echo "JOIN #public"

sleep 0.1

echo -e ">>${CYAN}PRIVMSG #public :hello everyone${NC}" >&2
echo "PRIVMSG #public :hello everyone"
