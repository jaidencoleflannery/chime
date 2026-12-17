#include <stdio.h>
#include <inttypes.h>
#include <stdlib.h>
#include <limits.h>
#include <string.h>

#include "services/project_handler/project_handler.h"
#include "services/input_scanner/input_scanner.h"
#include "shared/types/input_field.h"

int main(int argc, char *argv[]) {
	InputField *flags;
	if(!scan_input(argc, argv, &flags))
		return EXIT_FAILURE;

	if(!validate_project_directory())
		return EXIT_FAILURE;

	if(!strcasecmp(flags[ACTION_INDEX].value, ACTION_NEW)) {
		if(!create_project(flags[PROJECT_INDEX].value))
			return EXIT_FAILURE;
	} else if(!strcasecmp(flags[ACTION_INDEX].value, ACTION_START)) {
		if(!start_project(flags[PROJECT_INDEX].value))
			return EXIT_FAILURE;
	} else if(!strcasecmp(flags[ACTION_INDEX].value, ACTION_STOP)) {
		// if(!stop_project())
			return EXIT_FAILURE;
	} else {
		printf("Failure, assigned action was invalid.");
		return EXIT_FAILURE;
	}

	return EXIT_SUCCESS;
}

