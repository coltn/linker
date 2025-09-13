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
    char *output_path;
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

    // set up default flag
    const char *default_path = "links.md";

    command_flags_t flags = {
        .rank = LOW,
        .type = LINK,
        .link = "",
        .output_path = (char*)malloc(sizeof(char) * strlen(default_path) + 1),
    };

    if (!flags.output_path) {
        fprintf(stderr, "wasn't able to allocate memory for default file path\n");
        return 1;
    }

    strcpy(flags.output_path, default_path);

    for (int i = 1; i < argc; i ++) {

        FILE *mdFile = fopen(flags.output_path, "a");
        if (!mdFile) {
            fprintf(stderr, "could not open file at %s\n", flags.output_path);
            free(flags.output_path);
            return 1;
        }

        if (argv[i][0] == '-') {
        switch (argv[i][1]) {
            case 'P':
                    printf("\ndebug: found -P\n");
                    int size = strlen(argv[i + 1]) + 1;
                    flags.output_path = (char*)realloc(flags.output_path, sizeof(char) * size);
                    if (!flags.output_path) {
                        fprintf(stderr, "wasn't able to realloc flags.output_path for: %s\n", argv[i + 1]);
                        free(flags.output_path);
                        return 1;
                    }
                    strcpy(flags.output_path, argv[i + 1]);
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



    free(flags.output_path);
    return 0;
}
