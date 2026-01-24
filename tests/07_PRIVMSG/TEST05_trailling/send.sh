#!/bin/bash
CYAN='\033[0;36m'
NC='\033[0m'

echo -e ">>${CYAN}PASS irc${NC}" >&2
echo "PASS irc"

echo -e ">>${CYAN}NICK userempty${NC}" >&2
echo "NICK userempty"

# Realname présent mais vide
echo -e ">>${CYAN}USER userempty 0 * :${NC}" >&2
echo "USER userempty 0 * :"