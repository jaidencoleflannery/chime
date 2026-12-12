#include <stdlib.h>
#include <inttypes.h>
#include <stdbool.h>
#include <stdio.h>
#include <string.h>

#include "services/input_scanner/components/types/input_fields.h"
#include "services/input_scanner/input_scanner.h"

InputField input_fields[] = {
	{ .field_name = "status",		.value = 0 },
	{ .field_name = "project",	.value = 0 }
};

static bool validate_toggle_status(char *status) {
	if(strcmp(status, valid_statuses[0]))
		input_fields[0].value = 1;
	else if(strcmp(status, valid_statuses[1]))
		input_fields[1].value = 1;

	if((input_fields[0].value != 1)
	|| (input_fields[0].value != 0)) {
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

static bool validate_target_project() {
	if(input_fields[1].value < 0) {
		printf("Failure, invalid input. Project ID must be a positive integer.");
		return false;
	}

	return true;
}

static bool get_target_project() {
	printf("Project ID: ");
	scanf("%" SCNd16, &(input_fields[1].value));	

	if(!validate_target_project())
		return false;

	return true;
}

bool validate_input(int num_arguments, char *arguments[], const InputField **flags) {
	if(num_arguments < 2) {
		if(!get_toggle_status())
			return false;
		if(!get_target_project())
			return false;
		*flags = input_fields;
	}

	return true;
}

