
#include <assert.h>
#include <stdio.h>
#include <string.h>
#include "hospital.h"

int main(void)
{
    Hospital hospital;
    hospital_init(&hospital);

    Patient p1 = {
        .id = 201,
        .name = "Aarav",
        .age = 25,
        .complaint = "Chest pain",
        .severity = 3
    };

    Patient p2 = {
        .id = 202,
        .name = "Riya",
        .age = 30,
        .complaint = "Breathing difficulty",
        .severity = 5
    };

    assert(hospital_register_patient(&hospital, p1) == 1);
    assert(hospital_register_patient(&hospital, p2) == 1);

    assert(hospital.patients.size == 2);
    assert(priority_queue_size(&hospital.emergency_queue) == 2);

    Patient *found = hospital_find_patient(&hospital, 201);
    assert(found != NULL);
    assert(strcmp(found->name, "Aarav") == 0);

    // Critical patient should be served first.
    Patient next;
    assert(priority_queue_peek(&hospital.emergency_queue, &next) == 1);
    assert(next.id == 202);

    // Dequeue does not remove the master registry record.
    assert(priority_queue_dequeue(&hospital.emergency_queue, &next) == 1);
    assert(next.id == 202);
    assert(hospital_find_patient(&hospital, 202) != NULL);

    hospital_destroy(&hospital);

    printf("All hospital manager tests passed!\n");
    return 0;
}
