#include <stdlib.h>
#include <string.h>
#include "queue.h"

Queue* queue_create(int cap, size_t elem_size) {
    Queue *q = malloc(sizeof(Queue));
    q->data = malloc(cap * elem_size);
    q->head = 0;
    q->tail = 0;
    q->size = 0;
    q->capacity = cap;
    q->elem_size = elem_size;
    return q;
}

void queue_free(Queue *q) {
    free(q->data);
    free(q);
}

void queue_push(Queue *q, void *val) {
    if (q->size == q->capacity)
        return;
        
    void *dest = (char*)q->data + q->tail * q->elem_size;
    memcpy(dest, val, q->elem_size);

    q->tail = (q->tail + 1) % q->capacity;
    q->size++;
}

int queue_pop(Queue *q, void *out) {
    if (q->size == 0)
        return 0;

    void *src = (char*)q->data + q->head * q->elem_size;
    memcpy(out, src, q->elem_size);

    q->head = (q->head + 1) % q->capacity;
    q->size--;

    return 1;
}

int queue_empty(Queue* q) {
    return q->size == 0;
}
