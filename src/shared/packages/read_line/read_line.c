#include <stdbool.h>
#include <stdio.h>
#include <string.h>

#include "read_line.h"

bool read_line(char *buffer, size_t size) {
	if(fgets(buffer, size, stdin) == NULL)
		return false;

	char *newline = strchr(buffer, '\n');
	if(newline == NULL)
		return false;

	*newline = '\0';
	return true;
}

