#ifndef STACK_H
#define STACK_H

#include <stdio.h>

typedef struct {
    void *data;
    int top;
    int capacity;
    size_t elem_size;
} Stack;

Stack* stack_create(int cap, size_t elem_size);
void stack_free(Stack *s);
void stack_push(Stack *s, void *val);
void stack_pop(Stack *s, void *out);
int stack_empty(Stack *s);

#endif
