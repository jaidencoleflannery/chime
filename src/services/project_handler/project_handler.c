#include <stdio.h>
#include <stdbool.h>

#include "shared/types/input_field.h"

bool validate_project(InputField project) {
	if(project.value < 0) {
		printf("Failure, project value was invalid.");
		return false;
	}
}

