#include <stdio.h>
#include <inttypes.h>
#include <stdlib.h>

#include "services/input_scanner/input_scanner.h"

int main(int argc, char *argv[]) {
	if(!validate_input(argc, argv))
		return EXIT_FAILURE;

	return EXIT_SUCCESS;
}

