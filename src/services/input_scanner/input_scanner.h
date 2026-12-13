#ifndef INPUT_SCANNER_H
#define INPUT_SCANNER_H

#include <stdbool.h>

#include "shared/types/input_field.h"

InputField input_fields[] = {
	{ .field_name = "status",		.value = -1 },
	{ .field_name = "project",	.value = -1 }
};

bool scan_input(int num_arguments, char *arguments[], InputField *flags[]);

#endif

