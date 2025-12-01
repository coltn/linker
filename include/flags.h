#ifndef FLAGS_H
#define FLAGS_H

#include <ctype.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>

#include "help.h"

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
    struct tm *timestamp;
} command_flags_t;

/*
typedef struct {
    char *year
} timestamp_t
*/

bool parseFlags(int argc, char **argv, command_flags_t *flags);
void destroyFlags(command_flags_t *flags);
command_flags_t *createFlags(void);

#endif
