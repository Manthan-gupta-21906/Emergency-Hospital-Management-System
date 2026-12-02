#ifndef QUEUE_H
#define QUEUE_H

#include "patient.h"

typedef struct
{
    Patient *patients;
    int size;
    int capacity;
} PriorityQueue;

// Queue lifecycle
void priority_queue_init(PriorityQueue *queue);
void priority_queue_destroy(PriorityQueue *queue);

// Queue operations
int priority_queue_enqueue(PriorityQueue *queue, Patient patient);
int priority_queue_dequeue(PriorityQueue *queue, Patient *patient);
int priority_queue_peek(const PriorityQueue *queue, Patient *patient);
int priority_queue_remove_by_id(PriorityQueue *queue, int patient_id);

// Utility operations
int priority_queue_is_empty(const PriorityQueue *queue);
int priority_queue_size(const PriorityQueue *queue);

#endif