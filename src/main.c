#include <stdio.h>
#include <stdlib.h>
#include <string.h>


// temp
const char *FILEPATH_OUT = "links.md"; 

// flags
typedef struct CommandFlags {
    link_importance_t rank;
    entry_type_t type;
    char *link;
    char *output_path;
} command_flags_t

typedef enum EntryType {
    LINK,
    ARTICLE,
} entry_type_t

typedef enum LinkImportance {
    LOW,
    MED,
    HIGH,
} link_importance_t



int main(int argc, char** argv) {

    // checking arguments 
    if (argc < 2) {
        // TODO
        printf("HELP MENU\n");
        return 0;
    }
    for (int i = 0; i < argc; i ++) {
        if (!argv[i]) {
            fprintf(stderr, "found invalid argv, argv[%i] == NULL", i);
            return 1;
        }
    }


    FILE *mdFile = fopen(FILEPATH_OUT, "a");
    if (!mdFile) {
        fprintf(stderr, "could not open file at %s\n", FILEPATH_OUT);
        return 1;
    }

    for (int arg = 1; arg < argc; arg ++) {
        if (argv[arg][0] == '-') {
            // skip current, and following arg
            arg ++;
            continue;
        }

        fputs(argv[arg], mdFile);
        fputs("\n", mdFile);
    }

    fclose(mdFile);

    return 0;
}
