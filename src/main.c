#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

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


void freeFlags(command_flags_t *flags);
bool writeFlagFile(command_flags_t flags);
bool handleFlagFile(command_flags_t flags);
bool writeLinkToFile(command_flags_t *flags, FILE *md_file);
bool overwiteOutputPath(FILE *dst_file, FILE *src_file);



int main(int argc, char** argv)
{
    // checking arguments 
    if (argc < 2) {
        // TODO
        printf("HELP MENU\n");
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
                        return 1;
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
    }

    freeFlags(&flags);
}

bool writeFlagFile(command_flags_t flags) 
{
    FILE *mdFile = fopen(flags.output_path, "a");
    if (!mdFile) {
        fprintf(stderr, "could not open file at %s\n", flags.output_path);
        freeFlags(&flags);
        return false;
    }

    writeLinkToFile(&flags, mdFile);

    fclose(mdFile);

    return true;

}

bool handleFlagFile(command_flags_t flags) 
{
    /*
     * handleFlagFile() is to handle finding date markdown header, and writing under currect date
    */

    const char *recent_header = "# Recent\n";
    const char *bydate_header = "# By Date\n";

    char date_header[HEADER_SIZE];
    time_t unix_t = time(NULL);
    struct tm date = *localtime(&unix_t);
    snprintf(date_header, HEADER_SIZE, "## %04d-%02d-%02d\n", 
             date.tm_year + 1900, 
             date.tm_mon + 1, 
             date.tm_mday
    );

    FILE *sourceFile = fopen(flags.output_path, "r");
    if (!sourceFile) {
        return writeFlagFile(flags);
    }

    const char *tmp_file_path = ".tmpfile";
    FILE *tmp_file = fopen(tmp_file_path, "w");
    if (!tmp_file) {
        fprintf(stderr, "could not open tmp file for handleFlagFile()");
        return false;
    }

    // printf("debug: made it\n");

    const int BUF_SIZE= 100;
    char buffer[BUF_SIZE];
    bool header_found = false;

    while (fgets(buffer, sizeof(buffer), sourceFile)) {

        if (strcmp(buffer, bydate_header) == 0) { 
            fputs(buffer, tmp_file);
            fgets(buffer, sizeof(buffer), sourceFile);
            if (strcmp(buffer, date_header) == 0) {
                fprintf(stderr, "\ndebug: current day found header!!\n");
                header_found = true;
                fputs(buffer, tmp_file);
                writeLinkToFile(&flags, tmp_file);
            } else {
                fprintf(stderr, "\ndebug: creating a new date header!!\n");
                fputs(date_header, tmp_file);
                writeLinkToFile(&flags, tmp_file);

                /* print the current buffer; should contain a previous date header */
                fputs(buffer, tmp_file);
            }

        /* 
         * not printing anything new, 
         * don't do anything for now except copy existing date 
         */
        } else {
            fputs(buffer, tmp_file);
        }

    }

    fclose(tmp_file);
    tmp_file = NULL;
    fclose(sourceFile);
    sourceFile = NULL;
    // remove(tmp_fileName);

    return true;
}

bool writeLinkToFile(command_flags_t *flags, FILE *md_file)
{
    if (flags->link) {
        if (flags->title) {
            fputs(" - [", md_file);
            fputs(flags->title, md_file);
            fputs("]", md_file);

        } else {
            fputs(" - [",md_file);
            fputs(flags->link, md_file);
            fputs("]", md_file);
        }
        fputs("(", md_file);
        fputs(flags->link, md_file);
        fputs(")", md_file);
        fputs("\n", md_file);

        return true;

    }

    return false;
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

/*
 * Think about maybe using stdio/rename() instead of copying data over.
 */

/* caller is responsible for opening/closing dst_file & src_file */
bool overwiteOutputPath(FILE *dst_file, FILE *src_file)
{
    if(!dst_file || !src_file) {
        fprintf(stderr, "error: overwriteOutputPath()\
                *dst_file or *src_file not a valid file ptr, or NULL\n");
        return false;
    }



    return true;
}
