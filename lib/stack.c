#include <stdlib.h>
#include <string.h>
#include "stack.h"

Stack* stack_create(int cap, size_t elem_size) {
    Stack *s = malloc(sizeof(Stack));
    s->data = malloc(cap * elem_size);
    s->top = -1;
    s->capacity = cap;
    s->elem_size = elem_size;
    return s;
}

void stack_free(Stack *s) {
    free(s->data);
    free(s);
}

void stack_push(Stack *s, void *val) {
    if (s->top + 1 < s->capacity) {
        s->top++;
        void *dest = (char*)s->data + s->top * s->elem_size;
        memcpy(dest, val, s->elem_size);
    }
}

void stack_pop(Stack *s, void *out) {
    if (s->top == -1) {
        return;
    }
    void *src = (char*)s->data + s->top * s->elem_size;
    memcpy(out, src, s->elem_size);
    s->top--;
}

int stack_empty(Stack *s) {
    return s->top == -1;
}
