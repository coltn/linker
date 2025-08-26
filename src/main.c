#include <stdio.h>
#include <stdlib.h>
#include <string.h>


const char *FILEPATH_OUT = "links.md"; 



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

    for (char **arg = argv + 1; *arg; arg ++) {
        fputs(*arg, mdFile);
        fputs("\n", mdFile);
    }

    fclose(mdFile);

    return 0;
}
