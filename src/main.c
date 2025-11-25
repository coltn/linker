#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#include "file_handling.h"
#include "flags.h"
#include "help.h"



int main(int argc, char** argv)
{

    // checking arguments 
    if (argc < 2) {
        // TODO
        helpMenu();
        exit(0);
    }
    for (int i = 0; i < argc; i ++) {
        if (!argv[i])
        {
            fprintf(stderr, "found invalid argv, argv[%i] == NULL", i);
            exit(1);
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
        .timestamp = time(NULL),
    };

    if (!flags.output_path) {
        fprintf(stderr, "wasn't able to allocate memory for default file path\n");
        exit(4);
    }
    strcpy(flags.output_path, default_path);

    if (!parseFlags(argc, argv, &flags)) {
        fprintf(stderr, "failed to parse flags\n");
        freeFlags(&flags);
        exit(3);
    }

    if (!handleFlagFile(&flags)) {
        fprintf(stderr, "Failed to write to file");
        freeFlags(&flags);
        exit(2);
    }

    freeFlags(&flags);
    exit(0);
}

