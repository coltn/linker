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
