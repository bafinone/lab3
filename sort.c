#include <stdlib.h>
#include "sort.h"

void insertion_sort(double *array, size_t count) {
    size_t i;
    size_t j;
    double current;
    for (i = 1; i < count; i++) {
        current = array[i];
        j=i;
        while (j > 0 && array[j-1] > current) {
            array[j] = array[j-1];
            j--;
        }
        array[j] = current;
    }
}

static void merge(double *array, double *temp,
                  size_t left, size_t mid, size_t right)
{
    size_t i = left;
    size_t j = mid;
    size_t k = left;

    while (i < mid && j < right) {
        if (array[i] <= array[j]) {
            temp[k++] = array[i++];
        }
        else {
            temp[k++] = array[j++];
        }
    }

    while (i < mid) {
        temp[k++] = array[i++];
    }

    while (j < right) {
        temp[k++] = array[j++];
    }

    for (i = left; i < right; i++) {
        array[i] = temp[i];
    }
}

static void merge_sort_rec(double *array, double *temp,
                           size_t left, size_t right)
{
    size_t mid;

    if (right - left < 2) {
        return;
    }

    mid = left + (right - left) / 2;

    merge_sort_rec(array, temp, left, mid);
    merge_sort_rec(array, temp, mid, right);

    merge(array, temp, left, mid, right);
}

int merge_sort(double *array, size_t count)
{
    double *temp;

    if (array == NULL && count > 0) {
        return 0;
    }

    if (count < 2) {
        return 1;
    }

    temp = malloc(count * sizeof(double));

    if (temp == NULL) {
        return 0;
    }

    merge_sort_rec(array, temp, 0, count);

    free(temp);

    return 1;
}