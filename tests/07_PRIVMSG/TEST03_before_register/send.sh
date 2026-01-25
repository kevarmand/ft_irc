#!/bin/bash
CYAN='\033[0;36m'
NC='\033[0m'

# Précondition utile: seed.sh lancé (BotanIrc connecté)

echo -e ">>${CYAN}PRIVMSG BotanIrc :hello${NC}" >&2
echo "PRIVMSG BotanIrc :hello"

sleep 0.1

echo -e ">>${CYAN}PING :OhYeahServer${NC}" >&2
echo "PING :OhYeahServer"
