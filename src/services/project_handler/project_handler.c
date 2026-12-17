#include <sys/stat.h>
#include <stdlib.h>
#include <stdbool.h>
#include <errno.h>
#include <stdio.h>
#include <limits.h>
#include <time.h>

#include "shared/packages/files/files.h"

#include "project_handler.h"

static bool directory_validated = false;
static bool project_validated = false;

bool validate_project_directory() {
	if(directory_validated)
		return true;

	char path[PATH_MAX];
	if(!get_path(path, PATH_MAX, ""))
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

	struct timespec start, end;
	timespec_get(&start, TIME_UTC);

	printf("Press <Enter> to stop the timer.");
	char input = ' ';
	scanf("%c", &input);

	timespec_get(&end, TIME_UTC);
	double elapsed_time = ((end.tv_sec - start.tv_sec) + ((end.tv_nsec - start.tv_nsec) / 1e9));

	char log_line[MAX_LOG_LINE_LENGTH];
	if(snprintf(log_line, sizeof log_line, "tracked_time: +%.4f\n", elapsed_time) == -1) {
		printf("Failure, could not build log line.");
		return false;
	}

	if(!write_file(project_name, log_line)) {
		printf("Failure, could not write log line.");
		return false;
	}

	return true;
}

