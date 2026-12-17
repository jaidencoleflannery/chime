#include <stdbool.h>
#include <sys/stat.h>
#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <limits.h>
#include <string.h>

#include "services/project_handler/project_handler.h"

#include "files.h"

bool get_path(char *full_path, int full_path_size, const char *target_path) {
	const char *home = getenv("HOME");
	if(home == NULL) {
		printf("Failure, could not resolve path.");
		return false;
	}

	int path_length = snprintf(full_path, full_path_size, "%s/%s%s", home, PROJECT_DIRECTORY, target_path);
	if((path_length < 0)
	|| (path_length >= full_path_size)) {
		printf("Failure, path length was too long.");
		return false;
	}

	return true;
}

bool validate_directory(char *path) {
	for(char *slash = strchr(path + 1, '/'); slash != NULL; slash = strchr(slash + 1, '/')) {
		*slash = '\0';
		mkdir(path, 0755);
		*slash = '/';
	}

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

bool check_file(const char *file_name) {
	char path[PATH_MAX];
	if(!get_path(path, sizeof(path), file_name))
		return false;

	FILE *file = fopen(path, "r");
	if(file == NULL) {
		printf("Failure, project file does not exist.");
		return false;
	}

	char header[MAX_FILE_HEADER_LENGTH];
	if((fgets(header, sizeof(header), file)) == NULL) {
		printf("Failure, could not read file header.");
		fclose(file);
		return false;
	}

	if(strcmp(PROJECT_FILE_HEADER, header)) {
		printf("Failure, project file's header was invalid.");
		fclose(file);
		return false;
	}

	fclose(file);
	return true;
}

bool create_file(const char *file_name) {
	char path[PATH_MAX];
	if(!get_path(path, sizeof(path), file_name))
		return false;

	FILE *file = fopen(path, "wx");
	if(file == NULL) {
		printf("Failure, project file already exists or could not be created.");
		return false;
	}

	fclose(file);
	return true;
}

bool write_file(const char *file_name, char *contents) {
	if(contents == NULL) {
		printf("Failure, provided file contents were NULL.");
		return false;
	}

	char path[PATH_MAX];
	if(!get_path(path, sizeof(path), file_name))
		return false;

	FILE *file = fopen(path, "a+");
	if(file == NULL) {
		printf("Failure, project file could not be found.");
		return false;
	}

	fprintf(file, "%s", contents);
	fclose(file);
	return true;
}

