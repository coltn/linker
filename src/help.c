#include <stdio.h>
#include "help.h"

void helpMenu(void)
{
    printf("---------------------------------------------------------------\n");
    printf("Flags:\n");
    printf("Set link: -L [url-link] (required)\n");
    printf("Set ouput file path: -P [file-path] (required)\n");
    printf("Set title: -T [title] (optional)\n");
    printf("If title not set, link will be used as title\n");
    printf("Set rank: -R [rank] (optional)\n");
    printf("LOW is default rank\n");
    printf("Set timestamp in output entry: -S (optional)\n");
    printf("no trailing arquement for -S is required\n");
    printf("---------------------------------------------------------------\n");
}
