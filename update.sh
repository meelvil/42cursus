#!/bin/sh
# Commit all changes and push them to the remote.
# Usage: ./update.sh ["commit message"]

set -e

# Work from the repo folder, wherever the script is called from.
cd "$(dirname "$0")"

message=${1:-updated}

git add -A

if git diff --cached --quiet; then
	echo "Nothing new to commit."
else
	echo "Files to be committed:"
	git diff --cached --name-status
	git commit -m "$message"
fi

# Get remote changes first, so the push isn't rejected.
git pull --rebase
git push

echo "Repository is up to date."
