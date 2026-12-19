#ifndef SEQUENCE_H
#define SEQUENCE_H

#include "stack.h"

int parse_numbers(const char *line, StackNode **top);
int read_numbers_file(const char *filename,
                      double *array,
                      size_t count);int read_numbers_file(const char *filename,
                      double *array,
                      size_t count);
#endif