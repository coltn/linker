
zenity --entry --title="$(wl-paste)" --text="Confirm a title for your link" | xargs -I % /home/coltn/data/projects/github/linker/bin/linker -P ~/data/test/bookmarks.md -L "$(wl-paste)" -T "%" -S
