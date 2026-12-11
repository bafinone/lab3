#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#include "sequence.h"
#include "sort.h"

#define DATASET_COUNT 7

typedef struct {
    const char *filename;
    size_t expected_count;
} TestFile;

static const TestFile test_files[DATASET_COUNT] = {
    {"tests/data_100.txt", 100},
    {"tests/data_250.txt", 250},
    {"tests/data_500.txt", 500},
    {"tests/data_1000.txt", 1000},
    {"tests/data_2000.txt", 2000},
    {"tests/data_4000.txt", 4000},
    {"tests/data_8000.txt", 8000}
};

static size_t repetitions_for(size_t count)
{
    if (count <= 250) {
        return 100;
    }
    if (count <= 1000) {
        return 30;
    }
    if (count <= 4000) {
        return 8;
    }
    return 2;
}

static int arrays_are_equal(const double *left, const double *right, size_t count)
{
    size_t i;

    for (i = 0; i < count; i++) {
        if (left[i] != right[i]) {
            return 0;
        }
    }

    return 1;
}

static int measure_one(const double *source, size_t count,
                       size_t initial_repetitions, double *insertion_time,
                       double *merge_time)
{
    const double minimum_batch_time = 0.02;
    size_t repetitions = initial_repetitions;
    double *work;
    double *insertion_result;
    double *merge_result;
    size_t i;

    insertion_result = malloc(count * sizeof(*insertion_result));
    merge_result = malloc(count * sizeof(*merge_result));
    if (insertion_result == NULL || merge_result == NULL) {
        free(insertion_result);
        free(merge_result);
        return 0;
    }

    while (1) {
        clock_t start;
        clock_t finish;
        double insertion_batch;
        double merge_batch;

        if (repetitions > (size_t)-1 / count ||
            repetitions * count > (size_t)-1 / sizeof(*work)) {
            free(insertion_result);
            free(merge_result);
            return 0;
        }

        work = malloc(repetitions * count * sizeof(*work));
        if (work == NULL) {
            free(insertion_result);
            free(merge_result);
            return 0;
        }

        for (i = 0; i < repetitions; i++) {
            memcpy(work + i * count, source, count * sizeof(*work));
        }

        start = clock();
        for (i = 0; i < repetitions; i++) {
            insertion_sort(work + i * count, count);
        }
        finish = clock();
        insertion_batch = (double)(finish - start) / CLOCKS_PER_SEC;
        memcpy(insertion_result, work, count * sizeof(*work));

        for (i = 0; i < repetitions; i++) {
            memcpy(work + i * count, source, count * sizeof(*work));
        }

        start = clock();
        for (i = 0; i < repetitions; i++) {
            if (!merge_sort(work + i * count, count)) {
                free(work);
                free(insertion_result);
                free(merge_result);
                return 0;
            }
        }
        finish = clock();
        merge_batch = (double)(finish - start) / CLOCKS_PER_SEC;
        memcpy(merge_result, work, count * sizeof(*work));
        free(work);

        if (!arrays_are_equal(insertion_result, merge_result, count)) {
            free(insertion_result);
            free(merge_result);
            return 0;
        }

        /* Увеличиваем размер серии, чтобы таймер успевал измерить короткие сортировки. */
        if ((insertion_batch < minimum_batch_time ||
             merge_batch < minimum_batch_time) && repetitions < 1000000) {
            repetitions *= 2;
            continue;
        }

        *insertion_time = insertion_batch / repetitions;
        *merge_time = merge_batch / repetitions;
        break;
    }

    free(insertion_result);
    free(merge_result);
    return 1;
}

int main(void)
{
    FILE *csv;
    size_t test_index;

    csv = fopen("benchmark.csv", "w");
    if (csv == NULL) {
        printf("Не удалось создать benchmark.csv.\n");
        return 1;
    }

    fprintf(csv, "size,insertion_seconds,merge_seconds\n");
    printf("Размер\tВставки, сек.\tСлияние, сек.\n");

    for (test_index = 0; test_index < DATASET_COUNT; test_index++) {
        double *numbers = NULL;
        size_t count = 0;
        size_t repetitions;
        double insertion_time;
        double merge_time;

        if (!read_numbers_file(test_files[test_index].filename, &numbers, &count)) {
            printf("Не удалось прочитать тестовый файл %s.\n",
                   test_files[test_index].filename);
            fclose(csv);
            return 1;
        }

        if (count != test_files[test_index].expected_count) {
            printf("В файле %s ожидалось %zu чисел, найдено %zu.\n",
                   test_files[test_index].filename,
                   test_files[test_index].expected_count, count);
            free(numbers);
            fclose(csv);
            return 1;
        }

        repetitions = repetitions_for(count);
        if (!measure_one(numbers, count, repetitions,
                         &insertion_time, &merge_time)) {
            printf("Ошибка при сравнении алгоритмов для размера %zu.\n", count);
            free(numbers);
            fclose(csv);
            return 1;
        }

        printf("%zu\t%.9f\t%.9f\n", count, insertion_time, merge_time);
        fprintf(csv, "%zu,%.12f,%.12f\n", count, insertion_time, merge_time);
        free(numbers);
    }

    fclose(csv);
    printf("\nРезультаты записаны в benchmark.csv.\n");
    return 0;
}
