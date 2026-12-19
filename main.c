#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <locale.h>

#ifdef _WIN32
#include <windows.h>
#endif

#include "stack.h"
#include "sequence.h"
#include "sort.h"
#include "storage.h"

#define INPUT_SIZE 1024
#define NAME_SIZE 256

void print_numbers(const char *title, double *array, size_t count)
{
    size_t i;

    printf("%s", title);

    for (i = 0; i < count; i++) {
        printf("%.2f ", array[i]);
    }

    printf("\n");
}

int run_once()
{
    StackNode *top = NULL;
    double *original = NULL;
    double *sorted = NULL;

    size_t count = 0;
    size_t i;

    char line[INPUT_SIZE];
    char filename[NAME_SIZE];

    int result = 0;

    printf("Введите числа через пробел: ");

    if (fgets(line, sizeof(line), stdin) == NULL) {
        printf("Ошибка ввода!\n");
        goto cleanup;
    }

    if (!parse_numbers(line, &top)) {
        printf("Некорректная последовательность чисел!\n");
        goto cleanup;
    }

    if (!stack_to_array(&top, &original, &count)) {
        printf("Ошибка преобразования стека в массив!\n");
        goto cleanup;
    }

    sorted = malloc(count * sizeof(double));

    if (sorted == NULL) {
        printf("Ошибка выделения памяти!\n");
        goto cleanup;
    }

    for (i = 0; i < count; i++) {
        sorted[i] = original[i];
    }

    print_numbers("\nИсходная последовательность: ", original, count);

    insertion_sort(sorted, count);

    print_numbers("Отсортированная последовательность: ", sorted, count);

    printf("\nВведите имя файла для сохранения (Enter — result.txt): ");

    if (fgets(filename, sizeof(filename), stdin) == NULL) {
        goto cleanup;
    }

    filename[strcspn(filename, "\r\n")] = '\0';

    if (filename[0] == '\0') {
        strcpy(filename, "result.txt");
    }

    if (!save_result(filename, original, sorted, count)) {
        printf("Ошибка сохранения файла!\n");
        goto cleanup;
    }

    printf("Результаты сохранены в файл %s\n", filename);

    result = 1;

    cleanup:

    free(original);
    free(sorted);
    stack_free(&top);

    return result;
}


int display_saved_file(const char *filename)
{
    double *original = NULL;
    double *sorted = NULL;

    size_t count = 0;

    if (!load_result(filename, &original, &sorted, &count)) {
        printf("Не удалось прочитать файл!\n");
        return 0;
    }

    print_numbers("Исходная последовательность: ", original, count);

    print_numbers("Отсортированная последовательность: ", sorted, count);

    free(original);
    free(sorted);

    return 1;
}


int main(int argc, char *argv[])
{
    char answer[16];

#ifdef _WIN32
    SetConsoleCP(CP_UTF8);
    SetConsoleOutputCP(CP_UTF8);
#endif

    setlocale(LC_ALL, ".UTF8");
    setlocale(LC_NUMERIC, "C");

    if (argc == 3 && strcmp(argv[1], "--file") == 0) {
        return display_saved_file(argv[2]) ? 0 : 1;
    }

    if (argc != 1) {
        printf("Использование: %s [--file имя_файла]\n", argv[0]);
        return 1;
    }

    do {
        run_once();

        printf("\nПовторить работу? (1 - да, 0 - нет): ");

        if (fgets(answer, sizeof(answer), stdin) == NULL) {
            break;
        }

    } while (answer[0] == '1');

    printf("Работа программы завершена.\n");

    return 0;
}