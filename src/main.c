#include <stdio.h>
#include <stdlib.h>
#include <string.h>


// temp
char FILEPATH_OUT[100];

// flags

typedef enum EntryType {
    LINK,
    ARTICLE,
} entry_type_t;

typedef enum LinkImportance {
    LOW,
    MED,
    HIGH,
} link_importance_t;

typedef struct CommandFlags {
    link_importance_t rank;
    entry_type_t type;
    char *link;
    char **output_path;
} command_flags_t;





int main(int argc, char** argv) {
    
    strcpy(FILEPATH_OUT, "links.md");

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



    for (int i = 1; i < argc; i ++) {

        FILE *mdFile = fopen(FILEPATH_OUT, "a");
        if (!mdFile) {
            fprintf(stderr, "could not open file at %s\n", FILEPATH_OUT);
            return 1;
        }

        if (argv[i][0] == '-') {
        switch (argv[i][1]) {
            case 'P':
                    printf("\ndebug: found -P\n");
                    strcpy(FILEPATH_OUT, argv[i + 1]);
                    printf("%s\n", FILEPATH_OUT);
                    
                    break;
                default:
                    printf("not a valid flag\n");

            }


            i ++;
            continue;
        }

        fputs(argv[i], mdFile);
        fputs("\n", mdFile);
        fclose(mdFile);
    }



    return 0;
}
