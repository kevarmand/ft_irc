#!/bin/bash
CYAN='\033[0;36m'
NC='\033[0m'

echo -e ">>${CYAN}PASS irc${NC}" >&2
echo "PASS irc"
echo -e ">>${CYAN}NICK kick03${NC}" >&2
echo "NICK kick03"
echo -e ">>${CYAN}USER kick03 0 * :kick03${NC}" >&2
echo "USER kick03 0 * :kick03"
sleep 0.1
echo -e ">>${CYAN}KICK #public${NC}" >&2
echo "KICK #public"
