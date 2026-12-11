#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <locale.h>

#ifdef _WIN32
#include <windows.h>
#endif

#include "sequence.h"
#include "stack.h"
#include "sort.h"
#include "storage.h"

#define INPUT_SIZE 65536
#define NAME_SIZE 512

static void print_numbers(const char *title, const double *numbers, size_t count)
{
    size_t i;

    printf("%s", title);
    for (i = 0; i < count; i++) {
        printf(" %.10g", numbers[i]);
    }
    putchar('\n');
}

static void remove_line_break(char *line)
{
    size_t length = strlen(line);

    while (length > 0 && (line[length - 1] == '\n' || line[length - 1] == '\r')) {
        line[length - 1] = '\0';
        length--;
    }
}

static int display_saved_file(const char *filename)
{
    double *original = NULL;
    double *sorted = NULL;
    size_t count = 0;

    if (!load_result(filename, &original, &sorted, &count)) {
        printf("Не удалось прочитать файл '%s'. Проверьте имя и формат файла.\n", filename);
        return 0;
    }

    print_numbers("Исходный ряд:", original, count);
    print_numbers("Отсортированный ряд:", sorted, count);

    free(original);
    free(sorted);
    return 1;
}

static int run_once(void)
{
    char line[INPUT_SIZE];
    char filename[NAME_SIZE];
    double *entered = NULL;
    double *original = NULL;
    double *sorted = NULL;
    size_t entered_count = 0;
    size_t count = 0;
    size_t i;
    Stack stack;
    int stack_ready = 0;
    int result = 0;

    printf("Введите числа через пробел: ");
    if (fgets(line, sizeof(line), stdin) == NULL) {
        return 0;
    }

    if (strchr(line, '\n') == NULL && !feof(stdin)) {
        int ch;
        while ((ch = getchar()) != '\n' && ch != EOF) {
        }
        printf("Слишком длинная строка. Попробуйте ввести ряд короче.\n");
        return 0;
    }

    if (!parse_numbers(line, &entered, &entered_count)) {
        printf("Ошибка: введите хотя бы одно корректное число, разделяя числа пробелами.\n");
        return 0;
    }

    stack_init(&stack);
    stack_ready = 1;

    for (i = 0; i < entered_count; i++) {
        if (!stack_push(&stack, entered[i])) {
            printf("Недостаточно памяти для создания стека.\n");
            goto cleanup;
        }
    }

    if (!stack_to_array(&stack, &original, &count)) {
        printf("Не удалось получить элементы из стека.\n");
        goto cleanup;
    }

    sorted = malloc(count * sizeof(*sorted));
    if (sorted == NULL) {
        printf("Недостаточно памяти для сортировки.\n");
        goto cleanup;
    }

    for (i = 0; i < count; i++) {
        sorted[i] = original[i];
    }

    insertion_sort(sorted, count);

    print_numbers("Исходный ряд:", original, count);
    print_numbers("После сортировки прямыми вставками:", sorted, count);

    printf("Имя файла для сохранения [result.txt]: ");
    if (fgets(filename, sizeof(filename), stdin) == NULL) {
        goto cleanup;
    }
    remove_line_break(filename);
    if (filename[0] == '\0') {
        strcpy(filename, "result.txt");
    }

    if (!save_result(filename, original, sorted, count)) {
        printf("Не удалось сохранить данные в файл '%s'.\n", filename);
        goto cleanup;
    }

    printf("Данные сохранены в файл '%s'.\n", filename);
    result = 1;

cleanup:
    free(entered);
    free(original);
    free(sorted);
    if (stack_ready) {
        stack_free(&stack);
    }
    return result;
}

int main(int argc, char *argv[])
{
    char answer[16];

    setlocale(LC_ALL, ".UTF8");
    setlocale(LC_NUMERIC, "C");

#ifdef _WIN32
    SetConsoleCP(CP_UTF8);
    SetConsoleOutputCP(CP_UTF8);
#endif

    if (argc == 3 && strcmp(argv[1], "--file") == 0) {
        return display_saved_file(argv[2]) ? 0 : 1;
    }

    if (argc != 1) {
        printf("Использование: %s [--file имя_файла]\n", argv[0]);
        return 1;
    }

    do {
        run_once();
        printf("\nПовторить работу? (y/n): ");
        if (fgets(answer, sizeof(answer), stdin) == NULL) {
            break;
        }
    } while (answer[0] == 'y' || answer[0] == 'Y' ||
             strncmp(answer, "д", 2) == 0 || strncmp(answer, "Д", 2) == 0);

    return 0;
}
