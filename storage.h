#ifndef STORAGE_H
#define STORAGE_H

#include <stddef.h>

int save_result(const char *filename,
                const double *original,
                const double *sorted,
                size_t count);

int load_result(const char *filename,
                double **original,
                double **sorted,
                size_t *count);

#endif