#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <errno.h>
#include <math.h>
#include "file_handling.h"


#define HEADER_SIZE 40


// flags

typedef enum EntryType
{
    LINK,
    ARTICLE,
} entry_type_t;

typedef enum LinkImportance
{
    LOW,
    MED,
    HIGH,
} link_importance_t;

typedef struct CommandFlags
{
    link_importance_t rank;
    entry_type_t type;
    char *link;
    char *title;
    char *output_path;
} command_flags_t;


void helpMenu(void);
void freeFlags(command_flags_t *flags);


int main(int argc, char** argv)
{
    // checking arguments 
    if (argc < 2) {
        // TODO
        helpMenu();
        return 0;
    }
    for (int i = 0; i < argc; i ++) {
        if (!argv[i])
        {
            fprintf(stderr, "found invalid argv, argv[%i] == NULL", i);
            return 1;
        }
    }

    // set up default flag
    const char *default_path = "links.md";

    command_flags_t flags = {
        .rank = LOW,
        .type = LINK,
        .link = NULL,
        .title = NULL,
        .output_path = (char*)malloc(sizeof(char) * strlen(default_path) + 1),
    };

    if (!flags.output_path) {
        fprintf(stderr, "wasn't able to allocate memory for default file path\n");
        return 1;
    }

    strcpy(flags.output_path, default_path);

    for (int i = 1; i < argc; i ++) {
        bool skip_next = false;


        if (argv[i][0] == '-') {
            if (i + 1 >= argc) {
                fprintf(stderr, "trailing flags, are not supported.\n");
                helpMenu();
                exit(1);
            }

            int size = strlen(argv[i + 1]) + 1;

            switch (argv[i][1]) {
                // -P == Set filepath
                case 'P':
                    printf("\ndebug: found -P\n"); // debug
                    flags.output_path = (char*)realloc(flags.output_path, 
                        sizeof(char) * size
                    );
                    if (!flags.output_path) {
                        fprintf(stderr, 
                            "wasn't able to realloc flags.output_path for: %s\n", 
                            argv[i + 1]);
                        freeFlags(&flags);
                        exit(1);
                    }

                    strcpy(flags.output_path, argv[i + 1]);

                    // skip next argv, because it's a file path and shouldn't be added to the file
                    skip_next = true;
                    break;

                // -L == Set link to save (can only save one)
                case 'L':
                    printf("\ndebug: found -L\n"); // debug

                    if (flags.link) {
                        printf("-L already assigned\n");
                    }

                    flags.link = (char*)malloc(sizeof(char) * size);
                    if (!flags.link) {
                        fprintf(stderr, "couldn't malloc flags.link for: %s\n", argv[i + 1]);
                        freeFlags(&flags);
                        exit(1);
                    }
                    
                    strcpy(flags.link, argv[i + 1]);
                    break;

                /* -- -T == Set title -- */
                case 'T':
                    printf("\ndebug: found -T\n"); // debug
                    if (flags.title) {
                        printf("-L already assigned\n");
                    }

                    flags.title = (char*)malloc(sizeof(char) * size);
                    if (!flags.title) {
                        fprintf(stderr, "couldn't malloc flags.title for: %s\n", argv[i + 1]);
                        freeFlags(&flags);
                        exit(1);
                    }
                    
                    strcpy(flags.title, argv[i + 1]);
                    break;


                default:
                    printf("not a valid flag\n");

            }

            // skip the next argv if true
            if (skip_next) {
                i ++;
            }
            continue;
        }


    }

    // outside of loop
    if (!handleFlagFile(flags)) {
        fprintf(stderr, "Failed to write to file");
        freeFlags(&flags);
        exit(2);
    }

    freeFlags(&flags);
    exit(0);
}


void freeFlags(command_flags_t *flags)
{
    if (flags->output_path) {
        fprintf(stderr, "debug: freeFlags() flags->output_path\n");
        free(flags->output_path);
        flags->output_path = NULL;
    }

    if (flags->link) {
        fprintf(stderr, "debug: freeFlags() flags->link\n");
        free(flags->link);
        flags->link = NULL;
    }

    if (flags->title) {
       fprintf(stderr, "debug: freeFlags() flags->title\n");
        free(flags->title);
        flags->title = NULL;
    }
}


void helpMenu(void)
{
    printf("---------------------------------------------------------------\n");
    printf("Flags:\n");
    printf("-L [url-link]\n");
    printf("-P [file-path]\n");
    printf("-T [title]\n");
    printf("---------------------------------------------------------------\n");
}
