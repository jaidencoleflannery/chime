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

	if((strlen(PROJECT_DIRECTORY) + full_path_size) > PATH_MAX) {
		printf("Failure, path length was too long.");
		return false;
	}

	char path_buffer[PATH_MAX];
	snprintf(path_buffer, sizeof(path_buffer), "%s%s", PROJECT_DIRECTORY, target_path);
	int path_length = snprintf(full_path, full_path_size, "%s/%s", home, path_buffer);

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

bool check_file(const char *file_name) {
	char path[PATH_MAX];
	if(!get_path(path, sizeof(path), file_name))
		return false;

	FILE *file = fopen(path, "r");
	if(file == NULL) {
		printf("Failure, project file does not exist.");
		fclose(file);
		return false;
	}

	char header[MAX_FILE_HEADER_LENGTH];
	if((fgets(header, sizeof(header), file)) != NULL) {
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

	FILE *file = fopen(path, "a+");
	if(file == NULL) {
		printf("Failure, project file could not be created.");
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
		fclose(file);
		return false;
	}

	fprintf(file, "%s", contents);
	fclose(file);
	return true;
}

