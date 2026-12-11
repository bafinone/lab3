#include "sort.h"

#include <stdlib.h>

void insertion_sort(double *array, size_t count)
{
    size_t i;

    for (i = 1; i < count; i++) {
        double current = array[i];
        size_t j = i;

        while (j > 0 && array[j - 1] > current) {
            array[j] = array[j - 1];
            j--;
        }

        array[j] = current;
    }
}

static void merge_parts(double *array, double *buffer,
                        size_t left, size_t middle, size_t right)
{
    size_t i = left;
    size_t j = middle;
    size_t k = left;

    while (i < middle && j < right) {
        if (array[i] <= array[j]) {
            buffer[k++] = array[i++];
        } else {
            buffer[k++] = array[j++];
        }
    }

    while (i < middle) {
        buffer[k++] = array[i++];
    }

    while (j < right) {
        buffer[k++] = array[j++];
    }

    for (i = left; i < right; i++) {
        array[i] = buffer[i];
    }
}

static void merge_sort_part(double *array, double *buffer,
                            size_t left, size_t right)
{
    size_t middle;

    if (right - left < 2) {
        return;
    }

    middle = left + (right - left) / 2;
    merge_sort_part(array, buffer, left, middle);
    merge_sort_part(array, buffer, middle, right);
    merge_parts(array, buffer, left, middle, right);
}

int merge_sort(double *array, size_t count)
{
    double *buffer;

    if (array == NULL && count != 0) {
        return 0;
    }

    if (count < 2) {
        return 1;
    }

    if (count > (size_t)-1 / sizeof(*buffer)) {
        return 0;
    }

    buffer = malloc(count * sizeof(*buffer));
    if (buffer == NULL) {
        return 0;
    }

    merge_sort_part(array, buffer, 0, count);
    free(buffer);
    return 1;
}
