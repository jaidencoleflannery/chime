#include <stdlib.h>
#include <inttypes.h>
#include <stdbool.h>
#include <stdio.h>
#include <string.h>
#include <errno.h>
#include <limits.h>

#include "shared/types/input_field.h"
#include "shared/packages/read_line/read_line.h"
#include "services/input_scanner/input_scanner.h"

InputField input_fields[] = {
	{ .field_name = "status",		.value = -1 },
	{ .field_name = "project",	.value = -1 }
};


static bool validate_toggle_status(char *status) {
	if(!strcasecmp(status, "start"))
		input_fields[0].value = 1;
	else if(!strcasecmp(status, "stop"))
		input_fields[0].value = 0;

	if(input_fields[0].value == -1) {
		printf("Failure, invalid input. Status must be \"start\" or \"stop\".");
		return false;
	}

	return true;
}

static bool get_toggle_status() {
	char status_input[(sizeof(char) * 6)];

	printf("Status [\"start\" || \"stop\"]: ");
	if(!read_line(status_input, sizeof(status_input))) {
		printf("Failure, could not read input for status.");
		return false;
	}

	if(!validate_toggle_status(status_input))
		return false;

	return true;
}


static bool validate_target_project(char *target) {
	char *end_pointer;
	errno = 0;
	long target_value = strtol(target, &end_pointer, 10);
	if(end_pointer == target) {
		printf("Failure, invalid input. Project ID was not a number.");
		return false;
	} else if((errno == ERANGE)
	|| (target_value > INT16_MAX)){
		printf("Failure, invalid input. Project ID was outside of the valid range.");
		return false;
	} else if(*end_pointer != '\0') {
		printf("Failure, invalid input. Project ID was an invalid string.");
		return false;
	} else if(target_value < 0) {
		printf("Failure, invalid input. Project ID must be a valid positive integer.");
		return false;
	}

	input_fields[1].value = target_value;
	return true;
}

static bool get_target_project() {
	char target_input[(sizeof(char) * 6)];

	printf("Project ID: ");
	if(!read_line(target_input, sizeof(target_input))) {
		printf("Failure, could not read input for project.");
		return false;
	}

	if(!validate_target_project(target_input))
		return false;

	return true;
}


static bool validate_input(size_t target, char *argument) {
	switch(target) {

		case 1:
			return validate_toggle_status(argument);

		case 2:
			return validate_target_project(argument);

		default:
			return false;

	}
}

static bool get_input(size_t target) {
	switch(target) {

		case 1:
			return get_toggle_status();

		case 2:
			return get_target_project();

		default:
			return false;

	}
}


bool scan_input(int num_arguments, char *arguments[], InputField *flags[]) {
	if(arguments == NULL) {
		printf("Failure, provided arguments were NULL.");
		return false;
	}

	for(size_t index = 1; index <= NUM_INPUT_FIELDS; ++index)
		if((num_arguments < index)
		|| (arguments[index] == NULL)) {
			if(!get_input(index))
				return false;
		} else {
			if(!validate_input(index, arguments[index]))
				return false;
		}

	*flags = input_fields;
	return true;
}

