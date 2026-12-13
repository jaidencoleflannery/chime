#include <sys/stat.h>
#include <stdlib.h>
#include <stdbool.h>
#include <errno.h>
#include <stdio.h>
#include <limits.h>

static bool validated = false;

bool validate_directory() {
	const char *home = getenv("HOME");
	if(home == NULL) {
		printf("Failure, could not identify home directory for project data storage.");
		return false;
	}

	char path[PATH_MAX];
	int path_length = snprintf(path, sizeof(path), "%s/.local/share/chime", home);
	if((path_length < 0)
	|| (path_length >= (int)sizeof(path))) {
		printf("Failure, configuration directory path was too long.");
		return false;
	}

	if((mkdir(path, 0755) == -1)
	&& (errno != EEXIST)) {
		printf("Failure, could not generate directory.");
		perror("mkdir");
		return false;
	}

	validated = true;
	return true;
}

