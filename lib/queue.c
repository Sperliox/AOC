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

Queue* queue_copy(const Queue *q) {
    if (!q || !q->data || q->capacity <= 0 || q->elem_size == 0) return NULL;
    Queue *new_q = malloc(sizeof(Queue));
    if (!new_q) return NULL;
    new_q->data = malloc((size_t)q->capacity * q->elem_size);
    if (!new_q->data) {
        free(new_q);
        return NULL;
    }
    memcpy(new_q->data, q->data, (size_t)q->capacity * q->elem_size);
    new_q->head = q->head;
    new_q->tail = q->tail;
    new_q->size = q->size;
    new_q->capacity = q->capacity;
    new_q->elem_size = q->elem_size;    
    return new_q;
}
