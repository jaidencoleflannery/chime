#include <stdio.h>
#include <inttypes.h>
#include <stdlib.h>

#include "services/input_scanner/input_scanner.h"
#include "shared/types/input_field.h"

int main(int argc, char *argv[]) {
	InputField **flags;
	if(!validate_input(argc, argv, flags))
		return EXIT_FAILURE;

	return EXIT_SUCCESS;
}

