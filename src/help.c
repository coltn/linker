#include <stdio.h>
#include "help.h"

void helpMenu(void)
{
    printf("---------------------------------------------------------------\n");
    printf("Flags:\n");
    printf("-L [url-link] (required)\n");
    printf("-P [file-path] (required)\n");
    printf("-T [title] (optional)\n");
    printf("---------------------------------------------------------------\n");
}
