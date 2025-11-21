#ifndef FILE_HANDLING_H
#define FILE_HANDLING_H
#include <stdio.h>
#include <string.h>
#include <time.h>
#include <errno.h>

#include "flags.h"

bool writeFlagFile(command_flags_t *flags);
bool handleFlagFile(command_flags_t *flags);
bool writeLinkToOpenFile(char *prefix, command_flags_t *flags, FILE *md_file);
void writeRecentLinkToOpenFile(FILE *src, FILE *dst, command_flags_t *flags);
#endif
