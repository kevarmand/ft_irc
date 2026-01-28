#!/bin/bash
set -u

cleanup() {
	kill 0
}
trap cleanup INT TERM

N="${1:-200}"

HOST="127.0.0.1"
PORT="6667"
PASS="irc"

NC_BIN="nc"
NC_ARGS="-C"

HOLD=5
STEP_DELAY=0.03

spawn_one() {
	local name="$1"
	(
		echo "PASS $PASS"
		echo "NICK $name"
		echo "USER $name 0 * :$name"
		echo "JOIN #public"
		sleep "$HOLD"
	) | $NC_BIN $NC_ARGS "$HOST" "$PORT" >/dev/null 2>&1 &
}

i=1
while [ "$i" -le "$N" ]; do
	name=$(printf "S%04d" "$i")
	spawn_one "$name"
	sleep "$STEP_DELAY"
	i=$((i + 1))
done

wait
