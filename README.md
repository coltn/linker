# linker
#### Video Demo: https://youtu.be/R8cUy6MiulA
#### Description:

`linker` is a lightweight, Unix-style command-line application written in C that helps you quickly store, organize, and revisit bookmarks or short notes. Rather than relying on a browser extension, online service, or proprietary sync platform, `linker` gives you full control over your stored links by writing entries directly into a human-readable Markdown file.

The core philosophy behind the project is simplicity and interoperability. `linker` is intentionally designed to be:

- Fast: one command or one keybind and the link is saved  
- Script-friendly: works seamlessly with shell scripts, pipes, and CLI utilities  
- Environment-agnostic: use it with any workflow  
- Future-proof: your data is plain Markdown  

Unlike browser-based bookmark managers, `linker` integrates into your desktop workflow, making saving something as natural as pressing a hotkey.

Use with a static site generator to use the bookmarks file as your browsers homepage.

##### Features

- Save links or text entries with optional metadata (title, priority, timestamp)
- Automatically maintain a Markdown file structured into:
  - A Recents section (most recent first)
  - Date-organized history
- Creates file automatically if it doesn’t exist
- Priority ranking system: `LOW`, `MED`, `HIGH`
- Fully scriptable, terminal forward application
- Searchable with `grep`, `fzf`, `ripgrep`,

#### Dependencies 


No dependencies are required for basic use.

Optional tools for workflow integration:

| Purpose | Tool examples |
|---------|--------------|
| Clipboard access | `wl-copy`, `cliphist`, `xclip`, `pbcopy` |
| GUI prompts | `zenity` |
| Clipboard aware save scripts | `wl-paste`, `xclip -o` |
| Hotkey integration | WM-dependent (Hyprland, Niri, Sway, i3, etc.) |


#### Building

`gcc` is required for using the `Makefile`.
Run `make`, and the binary `./bin/linker` will be created.
No other build dependencies required.


#### Usage

running `linker` will display the "help" menu.

```
 > ./bin/linker
---------------------------------------------------------------
Flags:
Set link: -L [url-link] (required)
Set ouput file path: -P [file-path] (required)
Set title: -T [title] (optional)
If title not set, link will be used as title
Set rank: -R [rank] (optional)
LOW is default rank
Set timestamp in output entry: -S (optional)
no trailing arquement for -S is required
---------------------------------------------------------------

```

Run the program manually with `linker -L <link> -T <title> -R LOW -S` 

Here is an example of a script you could use:
```
zenity --entry --title="$(wl-paste)" --text="Confirm a title for your link" | xargs -I % linker -P ~/data/test/bookmarks.md -L "$(wl-paste)" -T "%" -S
```

If you run `linker` with a new file that doesn't exist but is a valid path (like: `./bin/linker -S -P path/to/newfile.md -L google.ca`) the program will create a new mark down file, with headers for `# Recents` and `By Date`.
In the future, if you use the same file/path the `linker` will edit the existing file correctly.


Since everything is stored in plain text markdown, search through by your usual unix tools:
```
 > grep -i 'From: 2025-12' tests/debug.md
 1. [music](music.coltn.io) | From: 2025-12-07T10:57:30 | priority: LOW
 - [music](music.coltn.io) | From: 2025-12-07T10:57:30 | priority: LOW
```
Interactive search:
```
fzf < ~/data/bookmarks.md
```

Interactive searching script, that opens the selected URL in your browser and copys the link to your clipboard:
```sh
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
```


Examples of key binding in different window managers:
```
/* Niri */
Super+S hotkey-overlay-title="Save link in clipboard: linker" { spawn-sh "/path/to/script"; }

/* Hyprland */
bind = $mainMod, S, exec, sh /path/to/script

/* Sway */
bindsym $mod+S exec /path/to/script
```


# Examples

Markdown layout:

```md
# Recents
 1. [https://rss.coltn.io](Self hosted news feed) | From: 2025-11-17T17:00
 2. [https://music.coltn.io](my navidrome) | From: 2025-09-15T15:45 | Priority: Low

# By Date
## 2025-11-17
 - [https://rss.coltn.io](Self hosted news feed) | From: 2025-11-17T17:00

## 2025-09-15
 - [https://music.coltn.io](my navidrome) | From: 2025-09-15T15:45 | Priority: Low

```

