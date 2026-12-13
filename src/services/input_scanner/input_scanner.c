#include <stdlib.h>
#include <inttypes.h>
#include <stdbool.h>
#include <stdio.h>
#include <string.h>

#include "shared/types/input_field.h"
#include "services/input_scanner/input_scanner.h"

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
	size_t max_status_length = 6;

	char *status = malloc(sizeof(char) * max_status_length);
	printf("Status [\"start\" || \"stop\"]: ");
	scanf("%5s", status);

	if(!validate_toggle_status(status))
		return false;

	return true;
}


static bool validate_target_project(uint16_t target) {
	if(target == (uint16_t)-1) {
		printf("Failure, invalid input. Project ID must be a positive integer.");
		return false;
	}

	input_fields[1].value = target;
	return true;
}

static bool get_target_project() {
	int16_t target_input = -1;
	printf("Project ID: ");
	scanf("%" SCNd16, target_input);

	if(!validate_target_project(target_input))
		return false;

	return true;
}


static bool validate_input(size_t target, char *argument) {
	switch(target) {

		case 0:
			return validate_toggle_status(argument);

		case 1:
			return validate_target_project(*argument);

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

