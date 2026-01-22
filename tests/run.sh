#!/bin/bash
set -u

# =========================
# IRC manual test runner
# =========================
#
# Layout:
#   tests/
#     run.sh
#     PASS/_cmd.txt
#     PASS/TEST01_xxx/{send.sh,spec.txt}
#     JOIN/_cmd.txt
#     JOIN/TEST01_xxx/{send.sh,spec.txt}
#
# Run modes:
#   ./tests/run.sh           -> run all suites
#   ./tests/run.sh PASS      -> run suite PASS
#   ./tests/run.sh PASS 1    -> run only PASS/TEST01_*
#
# After each test:
#   Enter -> next test
#   r     -> replay
#   k     -> mark KO (log) then next
#   q     -> quit

# =========================
# Config (override via env)
# =========================
HOST="${HOST:-127.0.0.1}"
PORT="${PORT:-6667}"
PASS="${PASS:-irc}"

NC_BIN="${NC_BIN:-nc}"
NC_ARGS="${NC_ARGS:--C -w 1}"

# Colors (keep it minimal and consistent)
BANNER_COLOR='\033[1;33m'   # yellow/brown
CMD_COLOR='\033[0;36m'      # cyan (ONLY for input, used in send.sh)
ERROR_COLOR='\033[0;31m'    # red (runner errors only)
BOLD='\033[1m'
DIM='\033[2m'
RESET='\033[0m'

# Banner width (keep consistent)
BANNER_W=70

# =========================
# Small helpers
# =========================

repeat_char() {
	local ch="$1"
	local n="$2"
	local s=""
	while [ "$n" -gt 0 ]; do
		s="${s}${ch}"
		n=$((n - 1))
	done
	printf "%s" "$s"
}

banner_center() {
	# Print a centered banner line with '=' padding.
	# Example: ===== SUITE: PASS =====
	local text="$1"
	local len="${#text}"
	local pad_total=$((BANNER_W - len))
	local left=$((pad_total / 2))
	local right=$((pad_total - left))

	if [ "$pad_total" -lt 2 ]; then
		printf "%s\n" "$text"
		return
	fi
	printf "%b%s %s %s%b\n" \
		"$BANNER_COLOR" \
		"$(repeat_char "=" "$left")" \
		"$text" \
		"$(repeat_char "=" "$right")" \
		"$RESET"
}

banner_line() {
	# Print a full line banner using '-'
	local text="$1"
	printf "%b%s %s %s%b\n" \
		"$BANNER_COLOR" \
		"$(repeat_char "-" 20)" \
		"$text" \
		"$(repeat_char "-" 20)" \
		"$RESET"
}

banner_short() {
	# Short begin/end banner
	local text="$1"
	printf "%b==== %s ====%b\n" "$BANNER_COLOR" "$text" "$RESET"
}

is_number() {
	case "$1" in
		''|*[!0-9]*)
			return 1
			;;
		*)
			return 0
			;;
	esac
}

list_tests() {
	# prints full paths to TESTNN_* directories, sorted
	find "$1" -maxdepth 1 -type d -name 'TEST[0-9][0-9]_*' | sort
}

pick_test_by_number() {
	local suite_dir="$1"
	local n="$2"
	local nn
	local found

	printf -v nn "%02d" "$n"
	found="$(find "$suite_dir" -maxdepth 1 -type d -name "TEST${nn}_*" | sort | head -n 1)"
	if [ -z "$found" ]; then
		return 1
	fi
	echo "$found"
	return 0
}

# =========================
# Spec parsing (spec.txt)
# =========================
#
# spec.txt contains sections:
#   DESC:
#   EXPECT:
#   NOTE:   (optional)
#
# We keep parsing very simple:
# - detect section headers exactly
# - print titles in a subtle style
# - print content indented

print_spec_file() {
	local file="$1"
	local section=""
	local saw_desc=0
	local saw_expect=0

	if [ ! -f "$file" ]; then
		printf "%bMissing spec.txt%b\n" "$ERROR_COLOR" "$RESET"
		return 1
	fi

	while IFS= read -r line || [ -n "$line" ]; do
		case "$line" in
			"DESC:"|"EXPECT:"|"NOTE:")
				section="$line"
				if [ "$section" = "DESC:" ]; then
					saw_desc=1
					printf "%b%s%b\n" "$BOLD" "DESC" "$RESET"
				elif [ "$section" = "EXPECT:" ]; then
					saw_expect=1
					printf "%b%s%b\n" "$BOLD" "EXPECT" "$RESET"
				else
					printf "%b%s%b\n" "$BOLD" "NOTE" "$RESET"
				fi
				continue
				;;
		esac

		# Blank line: keep it (but only if we are inside a section)
		if [ -z "$line" ]; then
			if [ -n "$section" ]; then
				echo
			fi
			continue
		fi

		# Normal content line: indent for readability
		if [ -n "$section" ]; then
			printf "  %s\n" "$line"
		else
			# If someone forgets headers, still show the line
			printf "%s\n" "$line"
		fi
	done < "$file"

	# Minimal validation: DESC and EXPECT should exist
	if [ "$saw_desc" -eq 0 ] || [ "$saw_expect" -eq 0 ]; then
		printf "%bWarning:%b spec.txt should contain DESC: and EXPECT:\n" "$ERROR_COLOR" "$RESET"
	fi
	return 0
}

# =========================
# Experience runner
# =========================
run_experience() {
	# send.sh writes protocol lines on stdout (piped to nc)
	# send.sh prints "typed commands" on stderr (cyan) for the corrector
	local test_dir="$1"

	(
		cd "$test_dir" || exit 1
		chmod +x ./send.sh 2>/dev/null
		./send.sh
	) | $NC_BIN $NC_ARGS "$HOST" "$PORT"
}

prompt_next() {
	# Single-key prompt read from /dev/tty.
	# Then we erase the prompt line (so it doesn't pollute the correction).
	local suite="$1"
	local name="$2"
	local key

	printf "[space]=next  [r]=replay  [k]=KO  [q]=quit "
	IFS= read -r -n 1 key < /dev/tty
	printf "\r\033[2K"  # clear the whole prompt line
	echo

	case "$key" in
		' ')
			return 0
			;;
		''|$'\n'|$'\r')
			return 1
			;;
		r|R)
			return 1
			;;
		k|K)
			echo "$(date '+%F %T') KO   $suite/$name" >> "$ROOT_DIR/results.log"
			return 0
			;;
		q|Q)
			echo "$(date '+%F %T') QUIT $suite/$name" >> "$ROOT_DIR/results.log"
			exit 0
			;;
		*)
			return 1
			;;
	esac
}

# =========================
# Run one test
# =========================
run_one() {
	local test_dir="$1"
	local suite="$2"
	local name

	name="$(basename "$test_dir")"

	# Test banner
	banner_line "TEST: $name"

	# Contract check
	if [ ! -f "$test_dir/send.sh" ] || [ ! -f "$test_dir/spec.txt" ]; then
		printf "%bMissing send.sh or spec.txt%b\n" "$ERROR_COLOR" "$RESET"
		return 1
	fi

	# Print spec (expected behavior)
	print_spec_file "$test_dir/spec.txt"
	echo

	# Experience zone (delimited clearly)
	banner_short "DEBUT TEST"
	while true; do
		run_experience "$test_dir"
		if prompt_next "$suite" "$name"; then
			break
		fi
	done
	banner_short "FIN TEST"

	return 0
}

# =========================
# Run one suite
# =========================
run_suite() {
	local suite="$1"
	local suite_dir="$ROOT_DIR/$suite"
	local tests

	tests="$(list_tests "$suite_dir")"
	if [ -z "$tests" ]; then
		return 0
	fi

	# Suite banner + command usage line (once)
	banner_center "SUITE: $suite"
	if [ -f "$suite_dir/_cmd.txt" ]; then
		cat "$suite_dir/_cmd.txt"
	else
		printf "%b(no _cmd.txt)%b\n" "$DIM" "$RESET"
	fi
	echo

	for tdir in $tests; do
		run_one "$tdir" "$suite"
		echo
	done
	return 0
}

# =========================
# Entry point
# =========================
usage() {
	echo "Usage:"
	echo "  $0 [SUITE] [N]"
	echo ""
	echo "Examples:"
	echo "  $0              # run all suites"
	echo "  $0 PASS         # run all tests in tests/PASS/"
	echo "  $0 PASS 1       # run only tests/PASS/TEST01_*"
	echo ""
	echo "Env overrides:"
	echo "  HOST=127.0.0.1 PORT=6667 PASS=irc NC_ARGS=\"-w 2\" $0 PASS"
	exit 1
}

if [ $# -gt 2 ]; then
	usage
fi

ROOT_DIR="$(cd "$(dirname "$0")" && pwd)"

# Global target banner once
banner_center "Target: $HOST:$PORT (PASS=$PASS)"

# No-arg: run all suites found at root
if [ $# -eq 0 ]; then
	suites="$(find "$ROOT_DIR" -maxdepth 1 -type d ! -path "$ROOT_DIR" -printf "%f\n" | sort)"
	for s in $suites; do
		# run_suite() will silently skip folders without TESTNN_*
		run_suite "$s"
	done
	exit 0
fi

SUITE="$1"
SUITE_DIR="$ROOT_DIR/$SUITE"

if [ ! -d "$SUITE_DIR" ]; then
	printf "%bUnknown suite:%b %s\n" "$ERROR_COLOR" "$RESET" "$SUITE"
	echo "Available suites:"
	find "$ROOT_DIR" -maxdepth 1 -type d ! -path "$ROOT_DIR" -printf "  - %f\n" | sort
	exit 1
fi

# Suite + one test by number
if [ $# -eq 2 ]; then
	if ! is_number "$2"; then
		usage
	fi
	tdir="$(pick_test_by_number "$SUITE_DIR" "$2")" || {
		printf "%bTest not found:%b %s %s\n" "$ERROR_COLOR" "$RESET" "$SUITE" "$2"
		exit 1
	}
	banner_center "SUITE: $SUITE"
	if [ -f "$SUITE_DIR/_cmd.txt" ]; then
		cat "$SUITE_DIR/_cmd.txt"
		echo
	fi
	run_one "$tdir" "$SUITE"
	exit 0
fi

# Suite all tests
run_suite "$SUITE"
