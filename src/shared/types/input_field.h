#ifndef INPUT_FIELDS_H
#define INPUT_FIELDS_H

#include <stdint.h>

#define NUM_INPUT_FIELDS 2

#define ACTION_NEW 2
#define ACTION_START 1
#define ACTION_STOP 0

typedef struct {
	char *field_name;
	int16_t value;
} InputField;

#endif

