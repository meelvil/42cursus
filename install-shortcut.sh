#!/usr/bin/env bash
# Ubuntu: adds "Update 42" to the applications menu. Run once per machine,
# and again if the repo folder moves.
set -eu

dir=$(cd "$(dirname "$0")" && pwd)
apps="${XDG_DATA_HOME:-$HOME/.local/share}/applications"
mkdir -p "$apps"
# shortcut: needs gnome-terminal; change Exec if the machine uses another terminal.
cat > "$apps/update-42.desktop" <<DESKTOP
[Desktop Entry]
Type=Application
Name=Update 42
Exec=gnome-terminal --geometry=100x45 -- bash "$dir/update.sh"
Icon=utilities-terminal
Terminal=false
DESKTOP
echo 'Done: search "Update 42" in the applications menu.'
