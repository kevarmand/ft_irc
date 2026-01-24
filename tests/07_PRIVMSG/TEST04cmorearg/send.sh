#!/bin/bash
CYAN='\033[0;36m'
NC='\033[0m'

echo -e ">>${CYAN}PASS irc${NC}" >&2
echo "PASS irc"

echo -e ">>${CYAN}NICK usermore${NC}" >&2
echo "NICK usermore"

# USER avec arguments en trop avant le trailing
echo -e ">>${CYAN}USER usermore 0 * username more1 :Realname extra garbage${NC}" >&2
echo "USER usermore 0 * username more1 :Realname extra garbage"
