#!/usr/bin/env bash
# Commit all changes and push them to GitHub, with style.
# Usage: ./update.sh ["commit message"]

set -eo pipefail

# Work from the repo folder, wherever the script is called from.
cd "$(dirname "$0")"

message=${1:-updated}

# ─── Colours (turned off when output isn't a terminal, or NO_COLOR is set) ───
if [ -t 1 ] && [ -z "${NO_COLOR:-}" ]; then
	R=$'\e[0m' B=$'\e[1m' D=$'\e[2m'
	RED=$'\e[38;5;203m' GRN=$'\e[38;5;114m' YLW=$'\e[38;5;221m'
	BLU=$'\e[38;5;75m' MAG=$'\e[38;5;177m' CYN=$'\e[38;5;80m'
	GRADIENT=(51 45 39 33 63 99)
else
	R='' B='' D='' RED='' GRN='' YLW='' BLU='' MAG='' CYN=''
	GRADIENT=()
fi

# Where the three dots after UPDATING sit (rows 0-5 are the banner lines).
DOT_COLS=(75 77 79)
DOTROW=    # absolute screen row of the dots, once we know it
GLOW_PID=

# Draw text at (row, col) of the banner. With DOTROW known it uses absolute
# positions (safe while other output scrolls by below); otherwise it assumes the
# cursor sits on the line just after the banner.
at() {
	if [ -n "$DOTROW" ]; then
		printf '\e7\e[%d;%dH%s\e8' $((DOTROW + $1 - 4)) "$2" "$3"
	else
		printf '\e[%dA\e[%dG%s\e[%dB\r' $((6 - $1)) "$2" "$3" $((6 - $1))
	fi
}

# Make sure the whole run fits on screen below the banner, so it never scrolls
# out from under the glowing dots, and note the dots' screen row.
make_room() {
	[ ${#GRADIENT[@]} -gt 0 ] || return 0
	local rows row need files
	rows=$(tput lines 2>/dev/null) || return 0
	files=$(git status --porcelain 2>/dev/null | wc -l)
	need=$((32 + files))
	[ "$need" -lt "$rows" ] || return 0
	printf '\e[6n' >/dev/tty 2>/dev/null || return 0
	IFS='[;' read -rs -t 1 -d R _ row _ </dev/tty 2>/dev/null || return 0
	# Scroll just enough, then come back to where the banner will start.
	printf '\n%.0s' $(seq "$need"); printf '\e[%dA' "$need"
	row=$((row + need > rows ? rows - need : row))
	DOTROW=$((row + 5))    # one blank line, then banner rows 0-5
}

# Three little dots after UPDATING: each one bursts in with sparks in the
# banner's own colours. Plain static dots without colour.
dots() {
	local c
	if [ ${#GRADIENT[@]} -eq 0 ]; then
		for c in "${DOT_COLS[@]}"; do at 4 "$c" "▄"; done
		return
	fi
	local spark=$'\e[38;5;45m' ember=$'\e[38;5;99m'
	printf '\e[?25l'
	for c in "${DOT_COLS[@]}"; do
		at 4 "$c" "$B"$'\e[38;5;231m'"✸$R"                      # flash
		sleep 0.05
		at 4 "$c" "$B"$'\e[38;5;51m'"▄$R"                       # dot lands
		at 3 $((c - 1)) "$spark·$R"; at 3 $((c + 1)) "$spark·$R"  # sparks fly
		at 5 $((c - 1)) "$spark˙$R"; at 5 $((c + 1)) "$spark˙$R"
		sleep 0.06
		at 3 $((c - 1)) "$ember.$R"; at 3 $((c + 1)) "$ember.$R"  # embers fade
		at 5 $((c - 1)) " ";         at 5 $((c + 1)) " "
		sleep 0.05
		at 3 $((c - 1)) " ";         at 3 $((c + 1)) " "
	done
	if [ -n "$DOTROW" ]; then
		glow & GLOW_PID=$!
	else
		for c in "${DOT_COLS[@]}"; do at 4 "$c" "$B"$'\e[38;5;'"${GRADIENT[4]}m▄$R"; done
		printf '\e[?25h'
	fi
}

# Emissive pulse running through the UPDATING gradient, for as long as the
# script runs. Each frame is one write, so it never splits other output.
glow() {
	local heat=(51 45 39 33 63 99 63 33 39 45) f=0 i c frame
	trap 'exit 0' TERM
	while :; do
		frame=$'\e7' i=0
		for c in "${DOT_COLS[@]}"; do
			frame+=$'\e['"$DOTROW;${c}H$B"$'\e[38;5;'"${heat[$(((f + i * 2) % 10))]}m▄$R"
			i=$((i + 1))
		done
		printf '%s\e8' "$frame"
		f=$((f + 1))
		sleep 0.09
	done
}

# Stop the pulse and leave the dots lit.
stop_glow() {
	[ -n "$GLOW_PID" ] || return 0
	kill "$GLOW_PID" 2>/dev/null; wait "$GLOW_PID" 2>/dev/null
	GLOW_PID=
	local c
	for c in "${DOT_COLS[@]}"; do at 4 "$c" "$B"$'\e[38;5;51m'"▄$R"; done
}

banner() {
	local lines=(
		"██╗   ██╗ ██████╗  ██████╗   █████╗  ████████╗ ██╗ ███╗   ██╗  ██████╗"
		"██║   ██║ ██╔══██╗ ██╔══██╗ ██╔══██╗ ╚══██╔══╝ ██║ ████╗  ██║ ██╔════╝"
		"██║   ██║ ██████╔╝ ██║  ██║ ███████║    ██║    ██║ ██╔██╗ ██║ ██║  ███╗"
		"██║   ██║ ██╔═══╝  ██║  ██║ ██╔══██║    ██║    ██║ ██║╚██╗██║ ██║   ██║"
		"╚██████╔╝ ██║      ██████╔╝ ██║  ██║    ██║    ██║ ██║ ╚████║ ╚██████╔╝"
		" ╚═════╝  ╚═╝      ╚═════╝  ╚═╝  ╚═╝    ╚═╝    ╚═╝ ╚═╝  ╚═══╝  ╚═════╝"
	)
	local cols
	cols=$(tput cols 2>/dev/null || echo 80)
	[ "$cols" -ge 80 ] && make_room
	echo
	cols=$(tput cols 2>/dev/null || echo 80)
	if [ "$cols" -ge 76 ]; then
		local i
		for i in "${!lines[@]}"; do
			if [ ${#GRADIENT[@]} -gt 0 ]; then
				printf '  \e[38;5;%sm%s%s\n' "${GRADIENT[$i]}" "${lines[$i]}" "$R"
			else
				printf '  %s\n' "${lines[$i]}"
			fi
		done
		[ "$cols" -ge 80 ] && dots
	else
		printf '  %s%sUPDATING%s%s...%s\n' "$B" "$CYN" "$R" "$YLW$B" "$R"
	fi
	printf '\n  %s%s  ·  %s%s\n\n' "$D" "$(git rev-parse --abbrev-ref HEAD)" "$(date '+%a %d %b, %H:%M')" "$R"
}

step() { printf '  %s◆%s %s%s%s\n' "$MAG" "$R" "$B" "$1" "$R"; }
ok()   { printf '    %s✔%s %s\n' "$GRN" "$R" "$1"; }
info() { printf '    %s%s%s\n' "$D" "$1" "$R"; }

# Show git's own output dimmed and indented under the current step.
quiet() { "$@" 2>&1 | sed "s/^/    ${D}│ /;s/\$/${R}/"; }

# Keep the window open until Enter, with the key pulsing like the dots.
wait_enter() {
	[ -t 0 ] && [ -t 1 ] || return 0
	if [ ${#GRADIENT[@]} -eq 0 ]; then
		printf '  Press Enter to close'
		read -r _ || true
		return 0
	fi
	local heat=(51 45 39 33 63 99 63 33 39 45) f=0 rc
	printf '\e[?25l'
	while :; do
		printf '\r  %sPress%s \e[1;7;38;5;%sm ⏎ ENTER %s %sto close%s' "$D" "$R" "${heat[f % 10]}" "$R" "$D" "$R"
		rc=0
		read -rs -t 0.09 _ || rc=$?
		[ "$rc" -gt 128 ] || break    # above 128 = timed out, keep pulsing
		f=$((f + 1))
	done
}

# On exit: report any failure, then wait while the dots keep glowing.
finish() {
	local status=$?
	[ "$status" -eq 0 ] || printf '\n  %s✘ Something went wrong (exit %s).%s Stopped at the step above.\n\n' "$RED$B" "$status" "$R"
	wait_enter
	stop_glow
	if [ -t 1 ]; then printf '\e[?25h\n'; fi
	exit "$status"
}
trap finish EXIT

banner

# ─── 1. Stage ───────────────────────────────────────────────────────────────
step "Staging changes"
git add -A

if git diff --cached --quiet; then
	info "nothing new to commit"
	committed=no
else
	while IFS=$'\t' read -r status file rest; do
		case $status in
			A)  printf '    %s+%s %s\n' "$GRN" "$R" "$file" ;;
			M)  printf '    %s~%s %s\n' "$YLW" "$R" "$file" ;;
			D)  printf '    %s−%s %s%s%s\n' "$RED" "$R" "$D" "$file" "$R" ;;
			R*) printf '    %s→%s %s %s→%s %s\n' "$BLU" "$R" "$file" "$D" "$R" "$rest" ;;
			*)  printf '    %s?%s %s\n' "$D" "$R" "$file" ;;
		esac
	done < <(git diff --cached --name-status)
	stats=$(git diff --cached --shortstat | sed 's/^ *//')

	# ─── 2. Commit ──────────────────────────────────────────────────────────
	echo
	step "Committing"
	git commit --quiet -m "$message"
	ok "$(git log -1 --format='%h') ${D}“${message}”${R}"
	info "$stats"
	committed=yes
fi

# ─── 3. Sync ────────────────────────────────────────────────────────────────
echo
step "Syncing with GitHub"
quiet git pull --rebase --quiet
ok "up to date with remote"

# ─── 4. Push ────────────────────────────────────────────────────────────────
echo
step "Pushing"
ahead=$(git rev-list --count '@{u}..HEAD')
if [ "$ahead" -eq 0 ]; then
	info "nothing to push"
else
	quiet git push --quiet
	ok "$ahead commit(s) pushed"
fi

# ─── Done ───────────────────────────────────────────────────────────────────
url=$(git remote get-url origin | sed -E 's#^git@([^:]+):#https://\1/#; s#\.git$##')
echo
if [ "$committed" = yes ] || [ "$ahead" -gt 0 ]; then
	printf '  %s%s✨ All done!%s  %s%s/commit/%s%s\n\n' "$GRN" "$B" "$R" "$CYN" "$url" "$(git rev-parse --short HEAD)" "$R"
else
	printf '  %s%s✨ Already up to date.%s  %s%s%s\n\n' "$GRN" "$B" "$R" "$CYN" "$url" "$R"
fi
