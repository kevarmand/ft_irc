#!/bin/bash
CYAN='\033[0;36m'
NC='\033[0m'

# Précondition: seed.sh lancé (BotanIrc connecté et déjà dans #public)

echo -e ">>${CYAN}PASS irc${NC}" >&2
echo "PASS irc"
echo -e ">>${CYAN}NICK quit05${NC}" >&2
echo "NICK quit05"
echo -e ">>${CYAN}USER quit05 0 * :quit05${NC}" >&2
echo "USER quit05 0 * :quit05"

sleep 0.1

echo -e ">>${CYAN}JOIN #public${NC}" >&2
echo "JOIN #public"

sleep 0.1

echo -e ">>${CYAN}QUIT :bye${NC}" >&2
echo "QUIT :bye"

sleep 0.1

# Sonde post-QUIT: doit échouer (connexion fermée)
echo -e ">>${CYAN}PING :OhYeahServer${NC}" >&2
echo "PING :OhYeahServer"
