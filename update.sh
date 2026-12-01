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

banner() {
	local lines=(
		"██╗  ██╗ ██████╗   ██████╗ ██╗   ██╗ ██████╗  ███████╗ ██╗   ██╗ ███████╗"
		"██║  ██║ ╚════██╗ ██╔════╝ ██║   ██║ ██╔══██╗ ██╔════╝ ██║   ██║ ██╔════╝"
		"███████║  █████╔╝ ██║      ██║   ██║ ██████╔╝ ███████╗ ██║   ██║ ███████╗"
		"╚════██║ ██╔═══╝  ██║      ██║   ██║ ██╔══██╗ ╚════██║ ██║   ██║ ╚════██║"
		"     ██║ ███████╗ ╚██████╗ ╚██████╔╝ ██║  ██║ ███████║ ╚██████╔╝ ███████║"
		"     ╚═╝ ╚══════╝  ╚═════╝  ╚═════╝  ╚═╝  ╚═╝ ╚══════╝  ╚═════╝  ╚══════╝"
	)
	echo
	if [ "$(tput cols 2>/dev/null || echo 80)" -ge 76 ]; then
		local i
		for i in "${!lines[@]}"; do
			if [ ${#GRADIENT[@]} -gt 0 ]; then
				printf '  \e[38;5;%sm%s%s\n' "${GRADIENT[$i]}" "${lines[$i]}" "$R"
			else
				printf '  %s\n' "${lines[$i]}"
			fi
		done
	else
		printf '  %s%s42cursus%s\n' "$B" "$CYN" "$R"
	fi
	printf '\n  %s%s  ·  %s%s\n\n' "$D" "$(git rev-parse --abbrev-ref HEAD)" "$(date '+%a %d %b, %H:%M')" "$R"
}

step() { printf '  %s◆%s %s%s%s\n' "$MAG" "$R" "$B" "$1" "$R"; }
ok()   { printf '    %s✔%s %s\n' "$GRN" "$R" "$1"; }
info() { printf '    %s%s%s\n' "$D" "$1" "$R"; }

# Show git's own output dimmed and indented under the current step.
quiet() { "$@" 2>&1 | sed "s/^/    ${D}│ /;s/\$/${R}/"; }

# Say clearly what went wrong if any command fails.
trap 'status=$?; [ $status -ne 0 ] && printf "\n  %s✘ Something went wrong (exit %s).%s Stopped at the step above.\n\n" "$RED$B" "$status" "$R"' EXIT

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
