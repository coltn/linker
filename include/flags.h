#ifndef FLAGS_H
#define FLAGS_H

#include <stdlib.h>
#include <stdio.h>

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

#endif
