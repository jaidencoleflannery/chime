#include <stdbool.h>
#include <sys/stat.h>
#include <errno.h>
#include <stdio.h>
#include <stdlib.h>

#include "files.h"

bool get_path(char *full_path, int full_path_size, const char *target_path) {
	const char *home = getenv("HOME");
	if(home == NULL) {
		printf("Failure, could not resolve path.");
		return false;
	}

	int path_length = snprintf(full_path, full_path_size, "%s/%s", home, target_path);
	if((path_length < 0)
	|| (path_length >= full_path_size)) {
		printf("Failure, path length was too long.");
		return false;
	}

	return true;
}

bool validate_directory(char *path) {
	if((mkdir(path, 0755) == -1)
	&& (errno != EEXIST)) {
		perror("mkdir");
		return false;
	}

	struct stat file_metadata;
	if(stat(path, &file_metadata) == -1) {
		perror("stat");
		return false;
	}

	return S_ISDIR(file_metadata.st_mode);
}

