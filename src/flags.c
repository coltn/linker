#include "flags.h"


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
