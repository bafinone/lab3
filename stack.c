#include "stack.h"

#include <stdlib.h>

void stack_init(Stack *stack)
{
    stack->items = NULL;
    stack->size = 0;
    stack->capacity = 0;
}

static int stack_grow(Stack *stack)
{
    size_t new_capacity;
    double *new_items;

    if (stack->capacity > (size_t)-1 / 2) {
        return 0;
    }

    new_capacity = (stack->capacity == 0) ? 8 : stack->capacity * 2;
    if (new_capacity > (size_t)-1 / sizeof(*new_items)) {
        return 0;
    }

    new_items = realloc(stack->items, new_capacity * sizeof(*new_items));
    if (new_items == NULL) {
        return 0;
    }

    stack->items = new_items;
    stack->capacity = new_capacity;
    return 1;
}

int stack_push(Stack *stack, double value)
{
    if (stack->size == stack->capacity && !stack_grow(stack)) {
        return 0;
    }

    stack->items[stack->size] = value;
    stack->size++;
    return 1;
}

int stack_pop(Stack *stack, double *value)
{
    if (stack->size == 0 || value == NULL) {
        return 0;
    }

    stack->size--;
    *value = stack->items[stack->size];
    return 1;
}

int stack_to_array(Stack *stack, double **array, size_t *count)
{
    size_t i;
    double *result;

    if (stack == NULL || array == NULL || count == NULL) {
        return 0;
    }

    *array = NULL;
    *count = stack->size;

    if (stack->size == 0) {
        return 1;
    }

    result = malloc(stack->size * sizeof(*result));
    if (result == NULL) {
        return 0;
    }

    /* Стек извлекается с конца, поэтому заполняем массив справа налево. */
    for (i = stack->size; i > 0; i--) {
        if (!stack_pop(stack, &result[i - 1])) {
            free(result);
            return 0;
        }
    }

    *array = result;
    return 1;
}

void stack_free(Stack *stack)
{
    if (stack == NULL) {
        return;
    }

    free(stack->items);
    stack->items = NULL;
    stack->size = 0;
    stack->capacity = 0;
}
