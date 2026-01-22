#!/bin/bash

# =========================
# IRC seed client
# BotanIrc
# =========================
#
# This client:
# - connects once
# - registers cleanly
# - creates a few channels
# - sets simple modes
# - stays connected (idle)
#
# Purpose:
# - provide a stable environment for manual tests
# - existing nick
# - existing channels with known modes
#
# Stop with Ctrl+C

HOST="${HOST:-127.0.0.1}"
PORT="${PORT:-6667}"
PASS="${PASS:-irc}"

NC_BIN="${NC_BIN:-nc}"
NC_ARGS="${NC_ARGS:--C}"

NICK="BotanIrc"
USER="botanirc 0 * :BotanIrc seed client"

# Small pacing (not critical, just safe)
SLEEP=0.2

send() {
	echo "$1"
	sleep "$SLEEP"
}

(
	# --- Registration ---
	send "PASS $PASS"
	send "NICK $NICK"
	send "USER $USER"

	# --- Public channel ---
	send "JOIN #public"

	# --- Invite-only channel ---
	send "JOIN #invite"
	send "MODE #invite +i"

	# --- Keyed channel ---
	send "JOIN #keyed"
	send "MODE #keyed +k key123"

	# --- Limited channel ---
	send "JOIN #limited"
	send "MODE #limited +l 2"

	# --- Topic restricted channel ---
	send "JOIN #topiclock"
	send "MODE #topiclock +t"

	# --- Idle forever ---
	while true; do
		sleep 60
	done

) | $NC_BIN $NC_ARGS "$HOST" "$PORT"
