
#include <assert.h>
#include <stdio.h>
#include "queue.h"

int main(void)
{
    PriorityQueue queue;
    Patient patient;

    priority_queue_init(&queue);

    // Test 1: Queue starts empty.
    assert(priority_queue_is_empty(&queue));
    assert(priority_queue_size(&queue) == 0);

    // Test 2: Insert patients with different priorities.
    Patient p1 = {1, "Aman", 25, "Fever", 2, 1, PATIENT_WAITING};
    Patient p2 = {2, "Riya", 30, "Chest pain", 5, 2, PATIENT_WAITING};
    Patient p3 = {3, "Karan", 40, "Injury", 3, 3, PATIENT_WAITING};
    Patient p4 = {4, "Neha", 22, "Breathing difficulty", 5, 4, PATIENT_WAITING};

    assert(priority_queue_enqueue(&queue, p1));
    assert(priority_queue_enqueue(&queue, p2));
    assert(priority_queue_enqueue(&queue, p3));
    assert(priority_queue_enqueue(&queue, p4));

    assert(priority_queue_size(&queue) == 4);

    // Test 3: Highest severity should be at the front.
    assert(priority_queue_peek(&queue, &patient));
    assert(patient.id == 2);

    // Test 4: Equal severity patients should follow arrival order.
    assert(priority_queue_dequeue(&queue, &patient));
    assert(patient.id == 2);

    assert(priority_queue_dequeue(&queue, &patient));
    assert(patient.id == 4);

    // Test 5: Remaining patients follow severity order.
    assert(priority_queue_dequeue(&queue, &patient));
    assert(patient.id == 3);

    assert(priority_queue_dequeue(&queue, &patient));
    assert(patient.id == 1);

    // Test 6: Dequeue from an empty queue should fail safely.
    assert(!priority_queue_dequeue(&queue, &patient));
    assert(priority_queue_is_empty(&queue));

    // Test 7: Remove the root (highest-priority patient).
    Patient p5 = {5, "Arjun", 35, "Heart issue", 5, 5, PATIENT_WAITING};
    Patient p6 = {6, "Meera", 28, "Injury", 3, 6, PATIENT_WAITING};
    Patient p7 = {7, "Dev", 45, "Stroke", 4, 7, PATIENT_WAITING};

    assert(priority_queue_enqueue(&queue, p5));
    assert(priority_queue_enqueue(&queue, p6));
    assert(priority_queue_enqueue(&queue, p7));

    assert(priority_queue_remove_by_id(&queue, 7));
    assert(priority_queue_peek(&queue, &patient));
    assert(patient.id == 5);

    // Test 8: Remove a middle element.
    assert(priority_queue_remove_by_id(&queue, 6));
    assert(priority_queue_size(&queue) == 1);

    // Test 9: Remove the last remaining element.
    assert(priority_queue_remove_by_id(&queue, 5));
    assert(priority_queue_is_empty(&queue));

    // Test 10: Removing a nonexistent ID should fail.
    assert(!priority_queue_remove_by_id(&queue, 999));

    priority_queue_destroy(&queue);

    printf("All priority queue tests passed!\n");

    return 0;
}
