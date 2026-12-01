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

# Draw text at (row, col) of the banner just printed, then come back below it.
# Rows 0-5 are the banner lines; the cursor sits on the line after row 5.
at() { printf '\e[%dA\e[%dG%s\e[%dB\r' $((6 - $1)) "$2" "$3" $((6 - $1)); }

# Three little dots after UPDATING: each one bursts in with sparks,
# then all three glow in a warm pulse. Plain static dots without colour.
dots() {
	local cols=(75 77 79) c f
	if [ ${#GRADIENT[@]} -eq 0 ]; then
		for c in "${cols[@]}"; do at 4 "$c" "▄"; done
		return
	fi
	local spark=$'\e[38;5;208m' ember=$'\e[38;5;196m'
	printf '\e[?25l'
	for c in "${cols[@]}"; do
		at 4 "$c" "$B"$'\e[38;5;231m'"✸$R"                      # flash
		sleep 0.05
		at 4 "$c" "$B"$'\e[38;5;226m'"▄$R"                      # dot lands
		at 3 $((c - 1)) "$spark·$R"; at 3 $((c + 1)) "$spark·$R"  # sparks fly
		at 5 $((c - 1)) "$spark˙$R"; at 5 $((c + 1)) "$spark˙$R"
		sleep 0.06
		at 3 $((c - 1)) "$ember.$R"; at 3 $((c + 1)) "$ember.$R"  # embers fade
		at 5 $((c - 1)) " ";         at 5 $((c + 1)) " "
		sleep 0.05
		at 3 $((c - 1)) " ";         at 3 $((c + 1)) " "
	done
	# Emissive pulse: a warm glow travelling across the dots, twice.
	for f in 0 1 2 3 4 5 6 7; do
		local i=0
		for c in "${cols[@]}"; do
			local heat=(226 220 214 208 214 220)
			at 4 "$c" "$B"$'\e[38;5;'"${heat[$(((f + i) % 6))]}m▄$R"
			i=$((i + 1))
		done
		sleep 0.07
	done
	for c in "${cols[@]}"; do at 4 "$c" "$B"$'\e[38;5;220m'"▄$R"; done
	printf '\e[?25h'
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
	echo
	local cols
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

# Say clearly what went wrong if any command fails.
trap 'status=$?; [ -t 1 ] && printf "\e[?25h"; [ $status -ne 0 ] && printf "\n  %s✘ Something went wrong (exit %s).%s Stopped at the step above.\n\n" "$RED$B" "$status" "$R"' EXIT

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
