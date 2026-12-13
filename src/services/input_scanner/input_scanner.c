#include <stdlib.h>
#include <inttypes.h>
#include <stdbool.h>
#include <stdio.h>
#include <string.h>
#include <errno.h>
#include <limits.h>

#include "shared/types/input_field.h"
#include "services/input_scanner/input_scanner.h"

InputField input_fields[] = {
	{ .field_name = "status",		.value = -1 },
	{ .field_name = "project",	.value = -1 }
};


static bool validate_toggle_status(char *status) {
	if(strcasecmp(status, "start"))
		input_fields[0].value = 1;
	else if(strcasecmp(status, "stop"))
		input_fields[1].value = 1;

	if(input_fields[0].value == -1) {
		printf("Failure, invalid input. Status must be \"start\" or \"stop\".");
		return false;
	}

	return true;
}

static bool get_toggle_status() {
	bool function_status = true;

	size_t max_status_length = 6;
	char *status = malloc(sizeof(char) * max_status_length);

	printf("Status [\"start\" || \"stop\"]: ");
	scanf("%5s", status);

	if(!validate_toggle_status(status))
		function_status = false;

	free(status);

	return function_status;
}


static bool validate_target_project(char *target) {
	char *end_pointer;
	errno = 0;
	long target_value = strtol(target, &end_pointer, 10);
	if(end_pointer == target) {
		printf("Failure, invalid input. Project ID was not a number.");
		return false;
	} else if((errno == ERANGE)
	|| (target_value > INT_MAX)
	|| (target_value < INT_MIN)){
		printf("Failure, invalid input. Project ID was too large or too small.");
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
	bool function_status = true;

	size_t max_id_length = 6;
	char *target_input = malloc(sizeof(char) * max_id_length);

	printf("Project ID: ");
	scanf("%5s", target_input);

	if(!validate_target_project(target_input))
		function_status = false;

	free(target_input);

	return function_status;
}


static bool validate_input(size_t target, char *argument) {
	switch(target) {

		case 0:
			return validate_toggle_status(argument);

		case 1:
			return validate_target_project(argument);

		default:
			return false;

	}
}

static bool get_input(size_t target) {
	switch(target) {

		case 0:
			return get_toggle_status();

		case 1:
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

	for(size_t index = 0; index < NUM_INPUT_FIELDS; ++index)
		if((num_arguments < index)
		|| (arguments[index] == NULL))
			get_input(index);
		else
			validate_input(index, arguments[index]);

	*flags = input_fields;
	return true;
}

