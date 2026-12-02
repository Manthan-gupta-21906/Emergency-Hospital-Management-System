#include <stdlib.h>
#include "queue.h"

#define INITIAL_CAPACITY 10

// Returns 1 if patient a should be served before patient b.
static int has_higher_priority(Patient a, Patient b)
{
    if (a.severity != b.severity)
        return a.severity > b.severity;

    return a.arrival_order < b.arrival_order;
}

// Swap two patients.
static void swap_patients(Patient *a, Patient *b)
{
    Patient temp = *a;
    *a = *b;
    *b = temp;
}

// Move a patient upwards until the heap property is restored.
static void heapify_up(PriorityQueue *queue, int index)
{
    while (index > 0)
    {
        int parent = (index - 1) / 2;

        if (!has_higher_priority(queue->patients[index],
                                 queue->patients[parent]))
            break;

        swap_patients(&queue->patients[index],
                      &queue->patients[parent]);

        index = parent;
    }
}

// Move a patient downwards until the heap property is restored.
static void heapify_down(PriorityQueue *queue, int index)
{
    while (1)
    {
        int left = 2 * index + 1;
        int right = 2 * index + 2;
        int highest = index;

        if (left < queue->size &&
            has_higher_priority(queue->patients[left],
                                queue->patients[highest]))
            highest = left;

        if (right < queue->size &&
            has_higher_priority(queue->patients[right],
                                queue->patients[highest]))
            highest = right;

        if (highest == index)
            break;

        swap_patients(&queue->patients[index],
                      &queue->patients[highest]);

        index = highest;
    }
}

void priority_queue_init(PriorityQueue *queue)
{
    if (queue == NULL)
        return;

    queue->patients = malloc(INITIAL_CAPACITY * sizeof(Patient));
    queue->size = 0;
    queue->capacity = (queue->patients != NULL) ? INITIAL_CAPACITY : 0;
}

void priority_queue_destroy(PriorityQueue *queue)
{
    if (queue == NULL)
        return;

    free(queue->patients);
    queue->patients = NULL;
    queue->size = 0;
    queue->capacity = 0;
}

int priority_queue_enqueue(PriorityQueue *queue, Patient patient)
{
    if (queue == NULL || queue->patients == NULL)
        return 0;

    if (patient.severity < 1 || patient.severity > 5)
        return 0;

    if (queue->size == queue->capacity)
    {
        int new_capacity = queue->capacity * 2;
        #ifdef TESTING
            extern int test_fail_queue_allocation;

            Patient *new_patients = test_fail_queue_allocation
            ? NULL
            : realloc(queue->patients, new_capacity * sizeof(Patient));
        #else
            Patient *new_patients =
            realloc(queue->patients, new_capacity * sizeof(Patient));
        #endif

        if (new_patients == NULL)
            return 0;

        queue->patients = new_patients;
        queue->capacity = new_capacity;
    }

    queue->patients[queue->size] = patient;
    heapify_up(queue, queue->size);
    queue->size++;

    return 1;
}

int priority_queue_dequeue(PriorityQueue *queue, Patient *patient)
{
    if (queue == NULL || patient == NULL || queue->size == 0)
        return 0;

    *patient = queue->patients[0];

    queue->size--;

    if (queue->size > 0)
    {
        queue->patients[0] = queue->patients[queue->size];
        heapify_down(queue, 0);
    }

    return 1;
}


int priority_queue_remove_by_id(PriorityQueue *queue, int patient_id)
{
    if (queue == NULL || queue->size == 0 || patient_id <= 0)
        return 0;

    int index = -1;

    /* Find the patient in the heap. */
    for (int i = 0; i < queue->size; i++)
    {
        if (queue->patients[i].id == patient_id)
        {
            index = i;
            break;
        }
    }

    if (index == -1)
        return 0;

    /* Replace the removed patient with the last element. */
    queue->size--;

    if (index == queue->size)
        return 1;

    queue->patients[index] = queue->patients[queue->size];

    /* Restore the heap property. */
    if (index > 0)
    {
        int parent = (index - 1) / 2;

        if (has_higher_priority(
                queue->patients[index],
                queue->patients[parent]))
        {
            heapify_up(queue, index);
            return 1;
        }
    }

    heapify_down(queue, index);

    return 1;
}


int priority_queue_peek(const PriorityQueue *queue, Patient *patient)
{
    if (queue == NULL || patient == NULL || queue->size == 0)
        return 0;

    *patient = queue->patients[0];
    return 1;
}

int priority_queue_is_empty(const PriorityQueue *queue)
{
    return queue == NULL || queue->size == 0;
}

int priority_queue_size(const PriorityQueue *queue)
{
    return queue == NULL ? 0 : queue->size;
}