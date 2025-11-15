#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define HEADER_SIZE 40


// flags

typedef enum EntryType {
    LINK,
    ARTICLE,
} entry_type_t;

typedef enum LinkImportance {
    LOW,
    MED,
    HIGH,
} link_importance_t;

typedef struct CommandFlags {
    link_importance_t rank;
    entry_type_t type;
    char *link;
    char *title;
    char *output_path;
} command_flags_t;


bool write_file(command_flags_t flags);
bool handle_file(command_flags_t flags);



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

    // set up default flag
    const char *default_path = "links.md";

    command_flags_t flags = {
        .rank = LOW,
        .type = LINK,
        .link = "",
        .title = "",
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
                    flags.output_path = (char*)realloc(flags.output_path, sizeof(char) * size);
                    if (!flags.output_path) {
                        fprintf(stderr, "wasn't able to realloc flags.output_path for: %s\n", argv[i + 1]);
                        free(flags.output_path);
                        return 1;
                    }
                    strcpy(flags.output_path, argv[i + 1]);

                    // skip next argv, because it's a file path and shouldn't be added to the file
                    skip_next = true;
                    break;

                // -L == Set link to save (can only save one)
                case 'L':
                    printf("\ndebug: found -L\n"); // debug
                    if (strcmp(flags.link, "") != 0) {
                        printf("-L already assigned\n");
                    }

                    flags.link = (char*)malloc(sizeof(char) * size);
                    if (!flags.link) {
                        fprintf(stderr, "couldn't malloc flags.link for: %s\n", argv[i + 1]);
                        free(flags.output_path);
                    }
                    
                    strcpy(flags.link, argv[i + 1]);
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
    if (!handle_file(flags)){
        fprintf(stderr, "Failed to write to file");
    }
}

bool write_file(command_flags_t flags) {
    FILE *mdFile = fopen(flags.output_path, "a");
    if (!mdFile) {
        fprintf(stderr, "could not open file at %s\n", flags.output_path);
        free(flags.output_path);
        return false;
    }

    if (strcmp(flags.link, "") != 0) {
        if (strcmp(flags.title, "") != 0) {
            fputs(" - [", mdFile);
            fputs(flags.title, mdFile);
            fputs("]", mdFile);

        } else {
            fputs(" - [",mdFile);
            fputs(flags.link, mdFile);
            fputs("]", mdFile);
        }
        fputs("(", mdFile);
        fputs(flags.link, mdFile);
        fputs(")", mdFile);

    }

    fputs("\n", mdFile);
    fclose(mdFile);


    free(flags.output_path);
    return true;

}

bool handle_file(command_flags_t flags) {
    /*
     * handle_file() is to handle finding date markdown header, and writing under currect date
    */

    char md_header[HEADER_SIZE];
    time_t unix_t = time(NULL);
    struct tm date = *localtime(&unix_t);
    snprintf(md_header, HEADER_SIZE, "# %04d-%02d-%02d\n", date.tm_year + 1900, date.tm_mon + 1, date.tm_mday);
    printf("debug, test header: %s\n", md_header);
    printf("debug, test header length: %li\n", strlen(md_header));


    FILE *sourceFile = fopen(flags.output_path, "r");
    if (!sourceFile) {
        return write_file(flags);
    }

    const char *tmpFileName = ".tmpfile";
    FILE *tmpFile = fopen(tmpFileName, "w");
    if (!tmpFile) {
        fprintf(stderr, "could not open tmp file for handle_file()");
        return false;
    }

    // printf("debug: made it\n");

    int rb_size = 100;
    char buffer[rb_size];
    char last_read = '\n';

    char header_found[HEADER_SIZE];
    int length = 0; 


    while (fgets(buffer, sizeof(buffer), sourceFile)) {

        if (last_read != '\n') goto Set_last_read;
        if (buffer[0] == '#'){
            printf("\ndebug: found header!!\n");
            header_found[length ++] = buffer[0];
        } else {
            if (length > 0){
                if (header_found[length - 1] != '\0'){
                    if (buffer[0] == '\n'){
                        header_found[length ++] = '\0'; 
                    } else {
                        header_found[length ++] = buffer[0];
                    }
                }
            }
        }

        // save last char of current buffer to reference in the next read
        Set_last_read:
            last_read = buffer[strlen(buffer) - 1];
            printf("debug: goto was used!!\n");   

        
    }

    printf("debug, header_found: %s\n", buffer);

    fclose(tmpFile);
    fclose(sourceFile);
    remove(tmpFileName);

    return true;
}
