#ifndef STACK_H
#define STACK_H

#include <stddef.h>

typedef struct {
    double *items;
    size_t size;
    size_t capacity;
} Stack;

void stack_init(Stack *stack);
int stack_push(Stack *stack, double value);
int stack_pop(Stack *stack, double *value);
int stack_to_array(Stack *stack, double **array, size_t *count);
void stack_free(Stack *stack);

#endif
