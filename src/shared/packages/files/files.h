#ifndef FILES_H
#define FILES_H

#include <stdbool.h>

bool get_path(char *full_path, int full_path_size, const char *target_path);
bool validate_directory(char *path);
bool create_file(const char *file_name);
bool check_file(const char *file_name);
bool write_file(const char *file_name, char *contents);

#endif

