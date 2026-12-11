#include "sequence.h"

#include <ctype.h>
#include <errno.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>

static int append_number(double **numbers, size_t *count,
                         size_t *capacity, double value)
{
    double *new_numbers;
    size_t new_capacity;

    if (*count == *capacity) {
        if (*capacity > (size_t)-1 / 2) {
            return 0;
        }

        new_capacity = (*capacity == 0) ? 8 : *capacity * 2;
        if (new_capacity > (size_t)-1 / sizeof(**numbers)) {
            return 0;
        }

        new_numbers = realloc(*numbers, new_capacity * sizeof(**numbers));
        if (new_numbers == NULL) {
            return 0;
        }

        *numbers = new_numbers;
        *capacity = new_capacity;
    }

    (*numbers)[*count] = value;
    (*count)++;
    return 1;
}

int parse_numbers(const char *line, double **numbers, size_t *count)
{
    const char *position = line;
    size_t capacity = 0;

    if (line == NULL || numbers == NULL || count == NULL) {
        return 0;
    }

    *numbers = NULL;
    *count = 0;

    while (*position != '\0') {
        char *end;
        double value;

        while (isspace((unsigned char)*position)) {
            position++;
        }

        if (*position == '\0') {
            break;
        }

        errno = 0;
        value = strtod(position, &end);
        if (end == position || errno == ERANGE || !isfinite(value)) {
            free(*numbers);
            *numbers = NULL;
            *count = 0;
            return 0;
        }

        if (*end != '\0' && !isspace((unsigned char)*end)) {
            free(*numbers);
            *numbers = NULL;
            *count = 0;
            return 0;
        }

        if (!append_number(numbers, count, &capacity, value)) {
            free(*numbers);
            *numbers = NULL;
            *count = 0;
            return 0;
        }

        position = end;
    }

    if (*count == 0) {
        free(*numbers);
        *numbers = NULL;
        return 0;
    }

    return 1;
}

int read_numbers_file(const char *filename, double **numbers, size_t *count)
{
    FILE *file;
    size_t capacity = 0;
    int scan_result;

    if (filename == NULL || numbers == NULL || count == NULL) {
        return 0;
    }

    *numbers = NULL;
    *count = 0;

    file = fopen(filename, "r");
    if (file == NULL) {
        return 0;
    }

    while (1) {
        double value;

        scan_result = fscanf(file, "%lf", &value);
        if (scan_result == EOF) {
            break;
        }

        if (scan_result != 1 || !isfinite(value) ||
            !append_number(numbers, count, &capacity, value)) {
            free(*numbers);
            *numbers = NULL;
            *count = 0;
            fclose(file);
            return 0;
        }
    }

    if (ferror(file)) {
        free(*numbers);
        *numbers = NULL;
        *count = 0;
        fclose(file);
        return 0;
    }

    fclose(file);

    if (*count == 0) {
        free(*numbers);
        *numbers = NULL;
        return 0;
    }

    return 1;
}
