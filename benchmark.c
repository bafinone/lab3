#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <locale.h>

#include "sequence.h"
#include "sort.h"

#define MAX_COUNT 8000

typedef struct {
    const char *filename;
    size_t count;
} Test;

int arrays_equal(const double *a, const double *b, size_t count)
{
    size_t i;

    for (i = 0; i < count; i++) {
        if (a[i] != b[i]) {
            return 0;
        }
    }

    return 1;
}

int measure_insertion(const double *original,
                      size_t count, size_t repetitions,
                      double *result)
{
    double *data;
    clock_t start, finish;
    size_t i;

    data = malloc(count * repetitions * sizeof(double));

    if (data == NULL) {
        return 0;
    }

    for (i = 0; i < repetitions; i++) {
        memcpy(data + i * count, original, count * sizeof(double));
    }

    start = clock();

    for (i = 0; i < repetitions; i++) {
        insertion_sort(data + i * count, count);
    }

    finish = clock();

    if (start == (clock_t)-1 || finish == (clock_t)-1) {
        free(data);
        return 0;
    }

    *result = (double)(finish - start) /
              CLOCKS_PER_SEC / repetitions;

    free(data);
    return 1;
}

int measure_merge(const double *original,
                  size_t count, size_t repetitions,
                  double *result)
{
    double *data;
    clock_t start, finish;
    size_t i;

    data = malloc(count * repetitions * sizeof(double));

    if (data == NULL) {
        return 0;
    }

    for (i = 0; i < repetitions; i++) {
        memcpy(data + i * count, original, count * sizeof(double));
    }

    start = clock();

    for (i = 0; i < repetitions; i++) {
        if (!merge_sort(data + i * count, count)) {
            free(data);
            return 0;
        }
    }

    finish = clock();

    if (start == (clock_t)-1 || finish == (clock_t)-1) {
        free(data);
        return 0;
    }

    *result = (double)(finish - start) /
              CLOCKS_PER_SEC / repetitions;

    free(data);
    return 1;
}

int main()
{
    Test tests[] = {
        {"tests/data_100.txt", 100},
        {"tests/data_250.txt", 250},
        {"tests/data_500.txt", 500},
        {"tests/data_1000.txt", 1000},
        {"tests/data_2000.txt", 2000},
        {"tests/data_4000.txt", 4000},
        {"tests/data_8000.txt", 8000}
    };

    double original[MAX_COUNT];
    double insertion[MAX_COUNT];
    double merging[MAX_COUNT];

    double insertion_time, merge_time;

    size_t repetitions;
    size_t i;

    FILE *file;

    setlocale(LC_NUMERIC, "C");

    file = fopen("benchmark.csv", "w");

    if (file == NULL) {
        printf("Ошибка создания CSV!\n");
        return 1;
    }

    fprintf(file, "size,insertion_seconds,merge_seconds\n");

    for (i = 0; i < 7; i++) {

        if (!read_numbers_file(tests[i].filename,
                               original, tests[i].count)) {
            printf("Ошибка чтения тестового файла!\n");
            fclose(file);
            return 1;
        }

        if (tests[i].count <= 100) {
            repetitions = 1000;
        }
        else if (tests[i].count <= 250) {
            repetitions = 500;
        }
        else if (tests[i].count <= 500) {
            repetitions = 100;
        }
        else if (tests[i].count <= 1000) {
            repetitions = 30;
        }
        else if (tests[i].count <= 2000) {
            repetitions = 8;
        }
        else if (tests[i].count <= 4000) {
            repetitions = 3;
        }
        else {
            repetitions = 2;
        }

        if (!measure_insertion(original, tests[i].count,
                               repetitions, &insertion_time)) {
            fclose(file);
            return 1;
        }

        if (!measure_merge(original, tests[i].count,
                           repetitions, &merge_time)) {
            fclose(file);
            return 1;
        }

        memcpy(insertion, original, tests[i].count * sizeof(double));
        memcpy(merging, original, tests[i].count * sizeof(double));

        insertion_sort(insertion, tests[i].count);

        if (!merge_sort(merging, tests[i].count)) {
            fclose(file);
            return 1;
        }

        if (!arrays_equal(insertion, merging, tests[i].count)) {
            printf("Ошибка! Результаты сортировок различаются.\n");
            fclose(file);
            return 1;
        }

        fprintf(file, "%zu,%.12f,%.12f\n",
                tests[i].count, insertion_time, merge_time);

        printf("Обработано элементов: %zu\n", tests[i].count);
    }

    fclose(file);

    printf("\nРезультаты записаны в benchmark.csv\n");

    return 0;
}