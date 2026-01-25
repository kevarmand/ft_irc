#!/bin/bash
CYAN='\033[0;36m'
NC='\033[0m'

# Précondition utile: seed.sh lancé (BotanIrc connecté)

echo -e ">>${CYAN}PASS irc${NC}" >&2
echo "PASS irc"
echo -e ">>${CYAN}NICK msg06${NC}" >&2
echo "NICK msg06"
echo -e ">>${CYAN}USER msg06 0 * :msg06${NC}" >&2
echo "USER msg06 0 * :msg06"

sleep 0.1

echo -e ">>${CYAN}PRIVMSG BotanIrc :hello botan${NC}" >&2
echo "PRIVMSG BotanIrc :hello botan"
