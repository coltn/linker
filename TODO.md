# TODO

- [ ] Create a simple program that reads from stdin, and formats correctly to stdout
- [x] Decide how links will be saved (Markdown, CSV, Sqlite3
    - Store as Markdown as originally planned
- [ ] Figure out how to handle non-url saves
- [x] Create a `free_flag_struct()` func, that will go through the flag struct and free each element--then free the flag struct its self. 
- [x] Create a function that reads a .md file, and finds current days header--then inserts below that.
    - I think we will want latest on top (FIFO)--if the first date header is > today, then we should make a new header at the top of the file
- [ ] Parse MD content into a struct of some kind, so that the file can easily be loaded into memory for reading/writing/updating.
- [ ] Should everything be set by flags, or should somethings be on by default and then only turned off as needed?
- [ ] Consider updating flag parsing to use a flag table, and handler functions:

# Examples

## Flags table
```
static const struct {
    char key;
    bool requires_arg;
    void (*handler)(command_flags_t *flags, const char *arg);
} flag_table[] = {
    { 'L', true,  handle_L },
    { 'P', true,  handle_P },
    { 'T', true,  handle_T },
    { 'R', true,  handle_R },
    { 'S', false, handle_S },
};
```
