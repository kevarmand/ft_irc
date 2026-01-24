#!/bin/bash
CYAN='\033[0;36m'
NC='\033[0m'

# Précondition utile: seed.sh lancé (#topiclock existe et est en +t)

echo -e ">>${CYAN}PASS irc${NC}" >&2
echo "PASS irc"
echo -e ">>${CYAN}NICK topic07${NC}" >&2
echo "NICK topic07"
echo -e ">>${CYAN}USER topic07 0 * :topic07${NC}" >&2
echo "USER topic07 0 * :topic07"

sleep 0.1

echo -e ">>${CYAN}JOIN #topiclock${NC}" >&2
echo "JOIN #topiclock"

sleep 0.1

echo -e ">>${CYAN}TOPIC #topiclock :try change${NC}" >&2
echo "TOPIC #topiclock :try change"
