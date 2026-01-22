#!/bin/bash
CYAN='\033[0;36m'
NC='\033[0m'

echo -e ">>${CYAN}USER reg05 0 * :reg05${NC}" >&2
echo "USER reg05 0 * :reg05"
echo -e ">>${CYAN}PASS irc${NC}" >&2
echo "PASS irc"
echo -e ">>${CYAN}NICK reg05${NC}" >&2
echo "NICK reg05"
