#include "flags.h"
#include <time.h>

static struct tm *createTimeStamp(void);

bool parseFlags(int argc, char **argv, command_flags_t *flags)
{
    for (int i = 1; i < argc; i ++) {

        if (argv[i][0] == '-') {
            /* flags that don't require a following argument */
            switch (argv[i][1]) {
                /* -S == use timestamp in entry */
                case 'S':
                    printf("debug: found flag -S\n");
                    flags->show_timestamp = true;
                    continue;
            }

            /* flags that do require a following argument */
            if (i + 1 >= argc) {
                fprintf(stderr, "trailing flags, are not supported with -%c\n", argv[i][1]);
                helpMenu();
                return false;
            }

            int next_len = strlen(argv[i + 1]) + 1;
            char next[next_len];
            strcpy(next, argv[i + 1]);
            char next_upper[next_len];
            for (int j = 0; j < next_len; j ++) {
                next_upper[j] = toupper((unsigned char)next[j]);
            }


            switch (argv[i][1]) {
                // -P == Set filepath
                case 'P':
                    printf("\ndebug: found -P\n"); // debug
                    char *tmp = realloc(flags->output_path, 
                        sizeof(char) * next_len
                    );
                    if (!tmp) {
                        fprintf(stderr, 
                            "wasn't able to realloc flags->output_path for: %s\n", 
                            next);
                        return false;
                    }
                    flags->output_path = tmp;

                    strcpy(flags->output_path, next);
                    break;

                // -L == Set link to save (can only save one)
                case 'L':
                    printf("\ndebug: found -L\n"); // debug

                    if (flags->link) {
                        printf("-L already assigned\n");
                        free(flags->link);
                        flags->link = NULL;
                    }

                    flags->link = malloc(sizeof(char) * next_len);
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
                        free(flags->title);
                        flags->title = NULL;
                    }

                    flags->title = malloc(sizeof(char) * next_len);
                    if (!flags->title) {
                        fprintf(stderr, "couldn't malloc flags->title for: %s\n", argv[i + 1]);
                        return false;
                    }
                    
                    strcpy(flags->title, argv[i + 1]);
                    break;


                /* -R == Use rank in entry */
                case 'R':

                    if (strcmp(next_upper, "LOW") == 0) {
                        printf("debug: found LOW priority\n");
                        flags->rank = 0;
                    }
                    if (strcmp(next_upper, "MED") == 0) {
                        printf("debug: found MED priority\n");
                        flags->rank = 1;
                    }
                    if (strcmp(next_upper, "HIGH") == 0) {
                        printf("debug: found HIGH priority\n");
                        flags->rank = 2;
                    }
                    else {
                        fprintf(stderr, "unsupported rank: %s\n", next_upper);
                        printf("valid ranks: LOW, MED, HIGH\n");
                        printf("default rank if not set: LOW\n");
                        helpMenu();
                        return false;
                    }

                    break;

                default:
                    fprintf(stderr, "not a valid flag: -%c\n", argv[i][1]);
                    break;

            }
        }
    }

    /* parsing complete! now handle missing flags, and return */
    if (flags->link == NULL || flags->output_path == NULL) {
        printf("-L or -F was blank\n");
        helpMenu();
        return false;
    }

    return true;
}

command_flags_t *createFlags(void)
{
    command_flags_t *flags = malloc(sizeof(command_flags_t));
    if (!flags) {
        return NULL;
    }

    const char *default_path = "links.md";
    
    *flags = (command_flags_t) {
        .rank = LOW,
        .type = LINK,
        .link = NULL,
        .title = NULL,
        .output_path = malloc(sizeof(char) * strlen(default_path) + 1),
        .timestamp = createTimeStamp(),
        .show_timestamp = false,
    };

    if (!flags->output_path || !flags->timestamp) {
        fprintf(stderr, "wasn't able to allocate memory for default file path\
                        or timestamp\n");
        return NULL;
    }

    strcpy(flags->output_path, default_path);

    return flags;
}


void destroyFlags(command_flags_t *flags)
{
    if (flags->output_path) {
        fprintf(stderr, "debug: destroyFlags() flags->output_path\n");
        free(flags->output_path);
        flags->output_path = NULL;
    }

    if (flags->link) {
        fprintf(stderr, "debug: destroyFlags() flags->link\n");
        free(flags->link);
        flags->link = NULL;
    }

    if (flags->title) {
       fprintf(stderr, "debug: destroyFlags() flags->title\n");
        free(flags->title);
        flags->title = NULL;
    }

    if (flags->timestamp) {
       fprintf(stderr, "debug: destroyFlags() flags->timestamp\n");
        free(flags->timestamp);
        flags->timestamp = NULL;
    }

    free(flags);
}

static struct tm *createTimeStamp(void) 
{
    struct tm *date = malloc(sizeof(struct tm));
    if (!date) {
        return NULL;
    }

    time_t unix_time = time(NULL);
    *date = *localtime(&unix_time);
    date->tm_year; 
    date->tm_mon; 

    return date;

}
