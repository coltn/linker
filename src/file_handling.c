#include "file_handling.h"

bool writeDatedLinkToOpenFile(FILE *sourceFile, FILE *tmp_file, command_flags_t *flags);

#define HEADER_SIZE 40
const char *bydate_header = "# By Date\n";

bool writeFlagFile(command_flags_t *flags) 
{
    FILE *mdFile = fopen(flags->output_path, "w");
    if (!mdFile) {
        fprintf(stderr, "could not open file at %s\n", flags->output_path);
        return false;
    }

    fputs("# Recents\n", mdFile);
    fputs("\n", mdFile);
    fputs("---\n", mdFile);
    fputs(bydate_header, mdFile);

    fclose(mdFile);

    return true;

}

bool handleFlagFile(command_flags_t *flags)
{
    /*
     * handleFlagFile() is to handle finding date markdown header, and writing under currect date
    */

    FILE *sourceFile = NULL;
    sourceFile = fopen(flags->output_path, "r");
    if (!sourceFile) {
        if(!writeFlagFile(flags)) {
            fprintf(stderr, "could not create a new file at path");
            return false;
        } else {
            /* retry opening file again now that it has been created */
            sourceFile = fopen(flags->output_path, "r");
            if (!sourceFile) {
            fprintf(stderr, "could not read from new file that was created at path");
            return false;
            }
        }
    }

    const char *tmp_file_path = ".tmpfile";
    FILE *tmp_file = fopen(tmp_file_path, "w");
    if (!tmp_file) {
        fprintf(stderr, "could not open tmp file for handleFlagFile()");
        return false;
    }

    writeRecentLinkToOpenFile(sourceFile, tmp_file, flags);


    if (!writeDatedLinkToOpenFile(sourceFile, tmp_file, flags)) {
        fprintf(stderr, "could not write link under dated header");
        return false;
    }

    fclose(tmp_file);
    tmp_file = NULL;
    fclose(sourceFile);
    sourceFile = NULL;
    
    /* TODO: check dst permissions & look into issues with using rename() */
    if(rename(tmp_file_path, flags->output_path)) {
        fprintf(stderr, "failed to write %s to output_path: %s\n", 
                tmp_file_path, flags->output_path
        );
        perror("Error renaming file");
        fprintf(stderr, "Error code: %d\n", errno);
    }

    return true;
}

bool writeLinkToOpenFile(char *prefix, command_flags_t *flags, FILE *md_file)
{
    if (flags->link) {
        if (flags->title) {
            fputs(prefix, md_file);
            fputs("[", md_file);
            fputs(flags->title, md_file);
            fputs("]", md_file);

        } else {
            fputs(prefix, md_file);
            fputs("[", md_file);
            fputs(flags->link, md_file);
            fputs("]", md_file);
        }
        fputs("(", md_file);
        fputs(flags->link, md_file);
        fputs(")", md_file);

        if (flags->show_timestamp) {
            fputs(" | From: ", md_file);
            
            const int ts_len = 20;
            char ts[ts_len];
            snprintf(ts, ts_len, "%04d-%02d-%02dT%2d:%2d:%2d",
                     flags->timestamp->tm_year + 1900, 
                     flags->timestamp->tm_mon + 1, 
                     flags->timestamp->tm_mday,
                     flags->timestamp->tm_hour,
                     flags->timestamp->tm_min,
                     flags->timestamp->tm_sec
            );
            fputs(ts, md_file);
        }

        fputs(" | priority: ", md_file);
        switch (flags->rank) {
            case MED:
                fputs("MED", md_file);
                break;
            case HIGH:
                fputs("HIGH", md_file);
                break;
            default:
                fputs("LOW", md_file);
        }


        /* end with new line to complete the entry */
        fputs("\n", md_file);
        return true;

    }

    return false;
}


void writeRecentLinkToOpenFile(FILE *src, FILE *dst, command_flags_t *flags)
{
    printf("debug: printing under ' # Recents '\n");
    const int NUM_RECENTS = 3; /* make a flag later */
    int PREFIX_LEN = 6; /* TODO: change magic number to account for longer digits */
    const char *recent_header = "# Recents\n";
    char prefix[PREFIX_LEN]; 
    int i = 1;
    snprintf(prefix, PREFIX_LEN, " %i. ", i);
    PREFIX_LEN = strlen(prefix);

    const int BUF_SIZE= 100;
    char buffer[BUF_SIZE];

    while (fgets(buffer, sizeof(buffer), src)) {
        if (strcmp(buffer, recent_header) == 0) {
            fputs(buffer, dst);
            writeLinkToOpenFile(prefix, flags, dst);
            break;


        } else if (strncmp(buffer, "---", 3) == 0){
            fputs(buffer, dst);
            return;
        } else {
            fputs(buffer, dst);
        }

    }

    while (fgets(buffer, sizeof(buffer), src)) {

        if (strncmp(buffer, "---", 3) == 0) {
            fputs(buffer, dst);
            return; 
        } else if (strcmp(buffer, "\n") == 0) {
            fputs(buffer, dst);
            continue;
        }
        
        if ((i ++) < NUM_RECENTS) {
            printf("debug: prefix = %s\n", prefix);
            snprintf(prefix, PREFIX_LEN, " %i. ", i);
            for (int j = 0; j < PREFIX_LEN - 1; j ++) {
                buffer[j] = prefix[j];
            }
            fputs(buffer, dst);
        }
    }
}

bool writeDatedLinkToOpenFile(FILE *sourceFile, FILE *tmp_file, command_flags_t *flags)
{
    char date_header[HEADER_SIZE];
    snprintf(date_header, HEADER_SIZE, "## %04d-%02d-%02d\n", 
             flags->timestamp->tm_year + 1900, 
             flags->timestamp->tm_mon + 1, 
             flags->timestamp->tm_mday
    );


    // printf("debug: made it\n");

    const int BUF_SIZE= 100;
    char buffer[BUF_SIZE];


    while (fgets(buffer, sizeof(buffer), sourceFile)) {
        printf("Debug B1: buffer contains %s\n", buffer);

        if (strcmp(buffer, bydate_header) == 0) { 
            fputs(buffer, tmp_file);
            fgets(buffer, sizeof(buffer), sourceFile);
            printf("Debug B2: buffer contains %s\n", buffer);
            if (strcmp(buffer, date_header) == 0) {
                fprintf(stderr, "\ndebug: current day found header!!\n");
                fputs(buffer, tmp_file);
                writeLinkToOpenFile(" - ", flags, tmp_file);
            } else {
                fprintf(stderr, "\ndebug: creating a new date header!!\n");
                fputs(date_header, tmp_file);
                writeLinkToOpenFile(" - ", flags, tmp_file);

                /* 
                 * print the current buffer; 
                 * should contain a previous date header, unless @ EOF 
                 */
                if (strcmp(buffer, bydate_header) != 0 ) fputs(buffer, tmp_file);
            }

        /* 
         * not printing anything new, 
         * don't do anything for now except copy existing data
         */
        } else {
            fputs(buffer, tmp_file);
        }

    }

    return true;
}
