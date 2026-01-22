#!/bin/bash
CYAN='\033[0;36m'
NC='\033[0m'

# Précondition: seed.sh lancé (BotanIrc connecté)

echo -e ">>${CYAN}PASS irc${NC}" >&2
echo "PASS irc"

echo -e ">>${CYAN}NICK usercol${NC}" >&2
echo "NICK usercol"

# Username identique à BotanIrc (collision volontaire sur USERNAME)
echo -e ">>${CYAN}USER botanirc 0 * :Collision username${NC}" >&2
echo "USER botanirc 0 * :Collision username"
