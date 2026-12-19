#ifndef STACK_H
#define STACK_H
#include <stddef.h>
typedef struct StackNode {
    double value;
    struct StackNode *next;
} StackNode;

int stack_push(StackNode **top, double value); //dobav el
int stack_pop(StackNode **top, double *value); //izvlechenie
int stack_to_array(StackNode **top, double **array, size_t *count);
void stack_free(StackNode **top); //osvob pamyati

#endif