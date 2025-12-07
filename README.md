# linker
#### Video Demo:  <URL HERE>
#### Description:

CLI application written in C for quickly book marking / saving links or thoughts.
Using flags and simple bash scripts to automate the process, and hook into key bindings for seamless quick saving of links or articles.
Create a homepage that can be used in your web browser.
This 'homepage' is in the format of a markdown file. Which will keep your most recently saved links at the top.
Then have each article/link under a date header.
Each line containing a link should have the ability to contain information like a title, timestamp, ranking/priority and the link itself.
This way you can `grep` or use other tools to look through your collection later.
The philosophy behind this program is that it should be pluggable, and able to be used with other unix tools.
It should be desktop environment agnostic, as such most automated work flows would be built using scripts.

#### Dependencies 

All of these are optional.. The program can be used standalone.
But these dependencies are used with scripting for a more functional program.
- a shell of some kind (bash, zsh, etc)
- clipboard (cliphist, wl-copy)
- zenity (for prompts / gui)
- a way to map keybinds (built into most compositors/wm)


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

Search through by date with:
```
 > grep -i 'From: 2025-12' tests/debug.md
 1. [music](music.coltn.io) | From: 2025-12-07T10:57:30 | priority: LOW
 - [music](music.coltn.io) | From: 2025-12-07T10:57:30 | priority: LOW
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

