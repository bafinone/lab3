#include "storage.h"

#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static int write_numbers(FILE *file, const double *numbers, size_t count)
{
    size_t i;

    for (i = 0; i < count; i++) {
        if (fprintf(file, i == 0 ? "%.17g" : " %.17g", numbers[i]) < 0) {
            return 0;
        }
    }

    return fputc('\n', file) != EOF;
}

static int read_numbers(FILE *file, double *numbers, size_t count)
{
    size_t i;

    for (i = 0; i < count; i++) {
        if (fscanf(file, "%lf", &numbers[i]) != 1 || !isfinite(numbers[i])) {
            return 0;
        }
    }

    return 1;
}

int save_result(const char *filename, const double *original,
                const double *sorted, size_t count)
{
    FILE *file;
    int success;

    if (filename == NULL || original == NULL || sorted == NULL || count == 0) {
        return 0;
    }

    file = fopen(filename, "w");
    if (file == NULL) {
        return 0;
    }

    success = fprintf(file, "ORIGINAL %zu\n", count) >= 0 &&
              write_numbers(file, original, count) &&
              fprintf(file, "SORTED %zu\n", count) >= 0 &&
              write_numbers(file, sorted, count);

    if (fclose(file) != 0) {
        success = 0;
    }

    return success;
}

int load_result(const char *filename, double **original,
                double **sorted, size_t *count)
{
    FILE *file;
    char section[16];
    size_t original_count;
    size_t sorted_count;
    double *original_values = NULL;
    double *sorted_values = NULL;
    char extra[2];

    if (filename == NULL || original == NULL || sorted == NULL || count == NULL) {
        return 0;
    }

    *original = NULL;
    *sorted = NULL;
    *count = 0;

    file = fopen(filename, "r");
    if (file == NULL) {
        return 0;
    }

    if (fscanf(file, "%15s %zu", section, &original_count) != 2 ||
        strcmp(section, "ORIGINAL") != 0 || original_count == 0) {
        fclose(file);
        return 0;
    }

    if (original_count > (size_t)-1 / sizeof(*original_values)) {
        fclose(file);
        return 0;
    }

    original_values = malloc(original_count * sizeof(*original_values));
    if (original_values == NULL || !read_numbers(file, original_values, original_count)) {
        free(original_values);
        fclose(file);
        return 0;
    }

    if (fscanf(file, "%15s %zu", section, &sorted_count) != 2 ||
        strcmp(section, "SORTED") != 0 || sorted_count != original_count) {
        free(original_values);
        fclose(file);
        return 0;
    }

    if (sorted_count > (size_t)-1 / sizeof(*sorted_values)) {
        free(original_values);
        fclose(file);
        return 0;
    }

    sorted_values = malloc(sorted_count * sizeof(*sorted_values));
    if (sorted_values == NULL || !read_numbers(file, sorted_values, sorted_count)) {
        free(original_values);
        free(sorted_values);
        fclose(file);
        return 0;
    }

    /* После второго ряда в файле не должно оставаться посторонних данных. */
    if (fscanf(file, "%1s", extra) == 1) {
        free(original_values);
        free(sorted_values);
        fclose(file);
        return 0;
    }

    fclose(file);
    *original = original_values;
    *sorted = sorted_values;
    *count = original_count;
    return 1;
}
