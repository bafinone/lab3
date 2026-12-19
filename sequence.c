#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <errno.h>
#include <math.h>
#include "sequence.h"

int parse_numbers(const char *line, StackNode **top) {
    const char *position = line;
    char *end;
    double value;

    if (line == NULL || top == NULL) {
        return 0;
    }

    while (isspace((unsigned char)*position)) {
        position++;
    }

    if (*position == '\0') {
        return 0;
    }

    while (*position != '\0') {

        errno = 0;
        value = strtod(position, &end);

        if (end == position || errno == ERANGE || !isfinite(value)) {
            stack_free(top);
            return 0;
        }

        if (*end != '\0' && !isspace((unsigned char)*end)) {
            stack_free(top);
            return 0;
        }

        if (!stack_push(top, value)) {
            stack_free(top);
            return 0;
        }

        position = end;

        while (isspace((unsigned char)*position)) {
            position++;
        }
    }
    return 1;
}
int read_numbers_file(const char *filename,
                      double *array,
                      size_t count)
{
    FILE *file;
    size_t i;
    char extra;
    double value;

    if (filename == NULL || array == NULL) {
        return 0;
    }

    file = fopen(filename, "r");

    if (file == NULL) {
        return 0;
    }

    for (i = 0; i < count; i++) {
        if (fscanf(file, "%lf", &value) != 1 || !isfinite(value)) {
            fclose(file);
            return 0;
        }

        array[i] = value;
    }

    if (fscanf(file, " %c", &extra) == 1) {
        fclose(file);
        return 0;
    }

    fclose(file);
    return 1;
}