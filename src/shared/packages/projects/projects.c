#include <sys/stat.h>
#include <stdlib.h>
#include <stdbool.h>
#include <errno.h>
#include <stdio.h>
#include <limits.h>

static bool validated = false;

static bool find_directory(const char *path) {
	struct stat directory_metadata;
	if(stat(path, &directory_metadata) == -1)
		return false;

	return S_ISDIR(directory_metadata.st_mode);
}

static bool generate_directory(const char *path) {
}

bool validate_directory() {
	const char *home = getenv("HOME");
	if(home == NULL) {
		printf("Failure, could not identify home directory for project data storage.");
		return false;
	}

	char path[PATH_MAX];
	int path_length = snprintf(path, sizeof(path), "%s/.config", home);
	if((path_length < 0)
	|| (path_length >= (int)sizeof(path))) {
		printf("Failure, home directory configuration path was too long.");
		return false;
	}

	if(!find_directory(path))
		if(!generate_directory(path)) {
			printf("Failure, could not find or generate home directory configuration path for project data storage.");
			return false;
		}

	return true;
}

