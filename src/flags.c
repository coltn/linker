#include "flags.h"

bool parseFlags(int argc, char **argv, command_flags_t *flags)
{
    for (int i = 1; i < argc; i ++) {
        bool skip_next = false;


        if (argv[i][0] == '-') {
            if (i + 1 >= argc) {
                fprintf(stderr, "trailing flags, are not supported.\n");
                helpMenu();
                return false;
            }

            int size = strlen(argv[i + 1]) + 1;

            switch (argv[i][1]) {
                // -P == Set filepath
                case 'P':
                    printf("\ndebug: found -P\n"); // debug
                    flags->output_path = (char*)realloc(flags->output_path, 
                        sizeof(char) * size
                    );
                    if (!flags->output_path) {
                        fprintf(stderr, 
                            "wasn't able to realloc flags->output_path for: %s\n", 
                            argv[i + 1]);
                        return false;
                    }

                    strcpy(flags->output_path, argv[i + 1]);

                    // skip next argv, because it's a file path and shouldn't be added to the file
                    skip_next = true;
                    break;

                // -L == Set link to save (can only save one)
                case 'L':
                    printf("\ndebug: found -L\n"); // debug

                    if (flags->link) {
                        printf("-L already assigned\n");
                    }

                    flags->link = (char*)malloc(sizeof(char) * size);
                    if (!flags->link) {
                        fprintf(stderr, "couldn't malloc flags->link for: %s\n", argv[i + 1]);
                        return false;
                    }
                    
                    strcpy(flags->link, argv[i + 1]);
                    break;

                /* -- -T == Set title -- */
                case 'T':
                    printf("\ndebug: found -T\n"); // debug
                    if (flags->title) {
                        printf("-L already assigned\n");
                    }

                    flags->title = (char*)malloc(sizeof(char) * size);
                    if (!flags->title) {
                        fprintf(stderr, "couldn't malloc flags->title for: %s\n", argv[i + 1]);
                        return false;
                    }
                    
                    strcpy(flags->title, argv[i + 1]);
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

    return true;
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
