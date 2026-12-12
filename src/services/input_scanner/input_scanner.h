#ifndef INPUT_SCANNER_H
#define INPUT_SCANNER_H

#include <stdbool.h>

const char *valid_statuses[] = {
	"start",
	"stop"
};

bool validate_input(int num_arguments, char *arguments[]);

#endif

