# linker
#### Video Demo:  <URL HERE>
#### Description:
CLI application written in C for quickly book marking / saving links or thoughts.
Using flags and quick bash scripts to automate the process, and hook into key bindings for seamless quick saving of thoughts or articles.
The backend should be simple, plaintext is prioritized.
Links / Notes create a homepage that can be used in your web browser.

# TODO

- [ ] Create a simple program that reads from stdin, and formats correctly to stdout
- [x] Decide how links will be saved (Markdown, CSV, Sqlite3
    - Store as Markdown as originally planned
- [ ] Figure out how to handle non-url saves
- [ ] Create a `free_flag_struct()` func, that will go through the flag struct and free each element--then free the flag struct its self. 
- [ ] Create a function that reads a .md file, and finds current days header--then inserts below that.
    - I think we will want latest on top (FIFO)--if the first date header is > today, then we should make a new header at the top of the file
- [ ] Parse MD content into a struct of some kind, so that the file can easily be loaded into memory for reading/writing/updating.
- [ ] Should everything be set by flags, or should somethings be on by default and then only turned off as needed?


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

- Sections / headers
    - Could have a recents limit, like last 10 or 15 links saved.
    - Then maybe save things by priority, or tag, or topic? not sure yet
- Format
    - Maybe the program could take your custom title as a flag, if not provided then it could try getting the title using cURL if online and if not, then just use the url as the title.
 - Flags
    - maybe `-P` flag should be for "prompt" where a any arguements that were not specified are prompted for--this would be used in a case where a terminal should be spawned to take additional flags/arguements.


