#!/bin/bash
CYAN='\033[0;36m'
NC='\033[0m'

# USER avec paramètres insuffisants

echo -e ">>${CYAN}USER bob${NC}" >&2
echo "USER bob"

sleep 0.1

echo -e ">>${CYAN}USER bob 0 *${NC}" >&2
echo "USER bob 0 *"
