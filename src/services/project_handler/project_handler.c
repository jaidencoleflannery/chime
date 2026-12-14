#include <sys/stat.h>
#include <stdlib.h>
#include <stdbool.h>
#include <errno.h>
#include <stdio.h>
#include <limits.h>

#include "shared/packages/files/files.h"
#include "shared/types/input_field.h"

#include "project_handler.h"

static bool directory_validated = false;
static bool project_validated = false;

bool validate_project_directory() {
	if(directory_validated)
		return true;

	char path[PATH_MAX];
	if(!get_path(path, PATH_MAX, PROJECT_DIRECTORY))
		return false;

	if(!validate_directory(path))
		return false;

	directory_validated = true;
	return true;
}

bool create_project(char *project_name) {
	if(project_name == NULL) {
		printf("Failure, provided project name was NULL");
		return false;
	}

	if(!create_file(project_name))
		return false;

	if(!write_file(project_name, PROJECT_FILE_HEADER))
		return false;

	return true;
}

bool start_project(char *project_name) {
	if(!check_file(project_name))
		return false;


}

