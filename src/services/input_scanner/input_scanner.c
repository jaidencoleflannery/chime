#include <inttypes.h>
#include <stdbool.h>
#include <stdio.h>

#include "components/types/input_fields.h"

static const InputField input_fields[] = {
	{ "toggle_status",	0 },
	{ "offset",					0 }
};

static bool get_process_arguments() {
	const size_t num_fields = (sizeof(input_fields) / sizeof(input_fields[0]));
	for(size_t index = 0; index < num_fields; ++index)
		printf(
			"%s: %" PRId16 "\n",
			input_fields[index].field_name,
			input_fields[index].value
		);

	/*
	printf("Target project: ");
	scanf("%" SCNd16, &target_project);
	*/

	return true;
}

bool validate_input(int num_arguments, char *arguments[]) {
	int16_t target_project = -1;
	if(num_arguments < 2)
		get_process_arguments();

	return true;
}

