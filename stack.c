#include <stdlib.h>
#include "stack.h"

int stack_push(StackNode **top, double value) {
    StackNode *node; // указатель на узелд стека
    node = malloc(sizeof(StackNode)); // выделение динамической памяти
    if (node == NULL) {
        return 0;
    }
    node->value = value; // записываем число
    node->next = *top;
    *top = node;
    return 1;
}

int stack_pop(StackNode **top, double *value) {
    StackNode *temp;
    if (*top == NULL || value == NULL) {
        return 0;
    }
    temp = *top;
    *value = temp->value;
    *top = temp->next;
    free(temp);
    return 1;
}
void stack_free(StackNode **top) {
    StackNode *temp;
    while (*top != NULL) {
        temp = *top;
        *top = temp->next;
        free(temp);
    }
}

int stack_to_array(StackNode **top, double **array, size_t *count) {
    StackNode *current;
    size_t n=0;
    size_t i;
    double *result;
    if (top == NULL || array == NULL || count == NULL) {
        return 0;
    }
    *array = NULL;
    *count = 0;
    current = *top;
    while (current != NULL) {
        n++;
        current = current->next;
    }
    if (n == 0) {
        return 1;
    }
    if (n>(size_t)-1 / sizeof(double)) {
        return 0;
    }
    result = malloc(sizeof(double) * n);
    if (result == NULL) {
        return 0;
    }
    for (i=n; i>0; i--) {
        if (!stack_pop(top, &result[i-1])) {
            free(result);
            return 0;
        }
    }
    *array = result;
    *count = n;
    return 1;
}