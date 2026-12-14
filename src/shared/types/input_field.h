#ifndef INPUT_FIELDS_H
#define INPUT_FIELDS_H

#include <stdint.h>

#define NUM_INPUT_FIELDS 2

typedef struct {
	char *field_name;
	char *value;
} InputField;

#endif

