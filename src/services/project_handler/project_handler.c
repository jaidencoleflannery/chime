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

static bool validate_project(char *path, InputField project) {
	if((project.value < 0)
	|| (project.value > 1)) {
		printf("Failure, project values were invalid.");
		return false;
	}

	
}



