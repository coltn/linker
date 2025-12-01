#include <stdio.h>
#include <stdlib.h>

#include "file_handling.h"
#include "flags.h"
#include "help.h"



int main(int argc, char** argv)
{

    // checking arguments 
    if (argc < 2) {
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
    command_flags_t *flags = createFlags();
    if (!flags) {
        fprintf(stderr, "failed to createFlags()");
        exit(1);
    }

    if (!parseFlags(argc, argv, flags)) {
        fprintf(stderr, "failed to parse flags\n");
        destroyFlags(flags);
        exit(3);
    }

    if (!handleFlagFile(flags)) {
        fprintf(stderr, "Failed to write to file");
        destroyFlags(flags);
        exit(2);
    }

    destroyFlags(flags);
    exit(0);
}

