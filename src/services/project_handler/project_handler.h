#ifndef PROJECT_HANDLER_H
#define PROJECT_HANDLER_H

#define PROJECT_DIRECTORY		".local/share/chime/"
#define PROJECT_FILE_HEADER "#chime\n\n"

#define MAX_FILE_HEADER_LENGTH	8
#define MAX_LOG_LINE_LENGTH			32

#include <stdbool.h>

bool validate_project_directory();
bool create_project(char *project_name);
bool start_project(char *project_name);

#endif
