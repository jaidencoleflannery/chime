#include <stdlib.h>
#include <inttypes.h>
#include <stdbool.h>
#include <stdio.h>
#include <string.h>
#include <errno.h>
#include <limits.h>

#include "shared/types/input_field.h"
#include "shared/packages/read_line/read_line.h"

#include "input_scanner.h"

InputField input_fields[] = {
	{ .field_name = "action",		.value = NULL },
	{ .field_name = "project",	.value = NULL }
};

static bool validate_toggle_action(char *action) {
	if(!strcasecmp(action, ACTION_NEW))
		input_fields[0].value = ACTION_NEW;
	else if(!strcasecmp(action, ACTION_START))
		input_fields[0].value = ACTION_START;
	else if(!strcasecmp(action, ACTION_STOP))
		input_fields[0].value = ACTION_STOP;

	if(input_fields[0].value == NULL) {
		printf("Failure, invalid input. Status must be \"start\" or \"stop\".\n");
		return false;
	}

	return true;
}

static bool get_target_action() {
	char action_input[8];

	printf("Status [\"new\" || \"start\" || \"stop\"]: ");
	if(!read_line(action_input, sizeof(action_input))) {
		printf("Failure, could not read input for action.\n");
		return false;
	}

	if(!validate_toggle_action(action_input))
		return false;

	return true;
}

static bool validate_target_project(char *target) {
	if(target == NULL) {
		printf("Failure, provided target project name was NULL.\n");
		return false;
	}

	if(strlen(target) > MAX_PROJECT_LENGTH) {
		printf("Failure, project name exceeded the maximum length of %d.\n", MAX_PROJECT_LENGTH);
		return false;
	}

	if((target[0] == '\0')
	|| (target[0] == '.')
	|| (strchr(target, '/') != NULL)) {
		printf("Failure, project name must not be empty, start with '.', or contain '/'.\n");
		return false;
	}

	input_fields[1].value = target;
	return true;
}

static bool get_target_project() {
	static char target_input[MAX_PROJECT_LENGTH];

	printf("Project ID: ");
	if(!read_line(target_input, sizeof(target_input))) {
		printf("Failure, could not read input for project.\n");
		return false;
	}

	if(!validate_target_project(target_input))
		return false;

	return true;
}

static bool validate_input(size_t target, char *argument) {
	switch(target) {

		case 1:
			return validate_toggle_action(argument);

		case 2:
			return validate_target_project(argument);

		default:
			return false;

	}
}

static bool get_input(size_t target) {
	switch(target) {

		case 1:
			return get_target_action();

		case 2:
			return get_target_project();

		default:
			return false;

	}
}

bool scan_input(int num_arguments, char *arguments[], InputField *flags[]) {
	if(arguments == NULL) {
		printf("Failure, provided arguments were NULL.\n");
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

