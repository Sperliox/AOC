#ifndef QUEUE_H
#define QUEUE_H

#include <stddef.h>

typedef struct {
    void* data;   
    int head;
    int tail;
    int size;
    int capacity;
    size_t elem_size;
} Queue;

Queue* queue_create(int cap, size_t elem_size);
void queue_free(Queue *q);
void queue_push(Queue *q, void *val);
int queue_pop(Queue *q, void *out);
int queue_empty(Queue *q);


//Fait une deep copy de q
Queue* queue_copy(const Queue *q);

#endif
