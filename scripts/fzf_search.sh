#!/usr/bin/env bash

FILE="$1"

if [[ -z "$FILE" || ! -f "$FILE" ]]; then
    echo "Usage: $0 <markdown file>"
    exit 1
fi

# Extract URLs from markdown
# Matches:
# - (http...)
# - [text](link)
# - <http...>
# - plain https or http
URLS=$(grep -oE '\((https?://[^)]+)\)|<https?://[^>]+>|https?://[^ )"]+' "$FILE" | \
       sed -E 's/[<(]?(https?:\/\/[^)>]+)[>)]?/\1/' | sort -u)

if [[ -z "$URLS" ]]; then
    echo "No URLs found."
    exit 0
fi

# Use fzf to select one
SELECTED=$(echo "$URLS" | fzf --prompt="Select a link: ")

if [[ -z "$SELECTED" ]]; then
    echo "No selection made."
    exit 0
fi

# Copy to clipboard
if command -v wl-copy >/dev/null 2>&1; then
    echo -n "$SELECTED" | wl-copy
elif command -v xclip >/dev/null 2>&1; then
    echo -n "$SELECTED" | xclip -selection clipboard
fi

# Open with default browser
xdg-open "$SELECTED" >/dev/null 2>&1 &

echo "Opened and copied: $SELECTED"

