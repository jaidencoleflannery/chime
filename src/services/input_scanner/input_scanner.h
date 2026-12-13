#ifndef INPUT_SCANNER_H
#define INPUT_SCANNER_H

#include <stdbool.h>

#include "shared/types/input_field.h"

extern InputField input_fields[];

bool scan_input(int num_arguments, char *arguments[], InputField *flags[]);

#endif

