#include <stdio.h>
#include <inttypes.h>
#include <stdlib.h>
#include <limits.h>

#include "services/project_handler/project_handler.h"
#include "services/input_scanner/input_scanner.h"
#include "shared/types/input_field.h"

int main(int argc, char *argv[]) {
	InputField **flags;
	if(!scan_input(argc, argv, flags))
		return EXIT_FAILURE;

	if(!validate_project_directory())
		return EXIT_FAILURE;

	return EXIT_SUCCESS;
}

