#ifndef SEQUENCE_H
#define SEQUENCE_H

#include <stddef.h>

int parse_numbers(const char *line, double **numbers, size_t *count);
int read_numbers_file(const char *filename, double **numbers, size_t *count);

#endif
