#ifndef INPUT_SCANNER_H
#define INPUT_SCANNER_H

#include <stdbool.h>

#define MAX_PROJECT_LENGTH 128

#define ACTION_INDEX	0
#define PROJECT_INDEX 1

#define ACTION_NEW		"new"
#define ACTION_START	"start"
#define ACTION_STOP		"stop"

#include "shared/types/input_field.h"

extern InputField input_fields[];

bool scan_input(int num_arguments, char *arguments[], InputField *flags[]);

#endif

