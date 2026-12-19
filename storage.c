#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "storage.h"

int save_result(const char *filename,
                const double *original,
                const double *sorted,
                size_t count)
{
    FILE *file;
    size_t i;

    file = fopen(filename, "w");

    if (file == NULL) {
        return 0;
    }

    fprintf(file, "ORIGINAL %zu\n", count);

    for (i = 0; i < count; i++) {
        fprintf(file, "%.17g ", original[i]);
    }

    fprintf(file, "\nSORTED %zu\n", count);

    for (i = 0; i < count; i++) {
        fprintf(file, "%.17g ", sorted[i]);
    }

    fprintf(file, "\n");

    fclose(file);

    return 1;
}


int load_result(const char *filename,
                double **original,
                double **sorted,
                size_t *count)
{
    FILE *file;
    char label[16];
    size_t n, n2, i;
    double *a;
    double *b;

    if (filename == NULL || original == NULL ||
        sorted == NULL || count == NULL) {
        return 0;
    }

    *original = NULL;
    *sorted = NULL;
    *count = 0;

    file = fopen(filename, "r");

    if (file == NULL) {
        return 0;
    }

    if (fscanf(file, "%15s %zu", label, &n) != 2 ||
        strcmp(label, "ORIGINAL") != 0 || n == 0) {
        fclose(file);
        return 0;
    }

    if (n > (size_t)-1 / sizeof(double)) {
        fclose(file);
        return 0;
    }

    a = malloc(n * sizeof(double));
    b = malloc(n * sizeof(double));

    if (a == NULL || b == NULL) {
        free(a);
        free(b);
        fclose(file);
        return 0;
    }

    for (i = 0; i < n; i++) {
        if (fscanf(file, "%lf", &a[i]) != 1) {
            free(a);
            free(b);
            fclose(file);
            return 0;
        }
    }

    if (fscanf(file, "%15s %zu", label, &n2) != 2 ||
        strcmp(label, "SORTED") != 0 || n2 != n) {
        free(a);
        free(b);
        fclose(file);
        return 0;
    }

    for (i = 0; i < n; i++) {
        if (fscanf(file, "%lf", &b[i]) != 1) {
            free(a);
            free(b);
            fclose(file);
            return 0;
        }
    }

    if (fclose(file) != 0) {
        free(a);
        free(b);
        return 0;
    }

    *original = a;
    *sorted = b;
    *count = n;

    return 1;
}