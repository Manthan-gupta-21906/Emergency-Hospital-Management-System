
#include <assert.h>
#include <stdio.h>
#include <string.h>
#include "patient.h"

int main(void)
{
    PatientList list;
    patient_list_init(&list);

    // Register first patient.
    Patient p1 = {
        .id = 101,
        .name = "Aarav",
        .age = 25,
        .complaint = "Chest pain",
        .severity = 5
    };

    assert(patient_register(&list, p1) == 1);
    assert(list.size == 1);

    // Register second patient.
    Patient p2 = {
        .id = 102,
        .name = "Riya",
        .age = 30,
        .complaint = "Fever",
        .severity = 2
    };

    assert(patient_register(&list, p2) == 1);
    assert(list.size == 2);

    // Duplicate ID must be rejected.
    assert(patient_register(&list, p1) == 0);
    assert(list.size == 2);

    // Search for an existing patient.
    Patient *found = patient_find_by_id(&list, 102);
    assert(found != NULL);
    assert(strcmp(found->name, "Riya") == 0);

    // Search for a nonexistent patient.
    assert(patient_find_by_id(&list, 999) == NULL);

    // Arrival order must be assigned automatically.
    assert(patient_find_by_id(&list, 101)->arrival_order == 1);
    assert(patient_find_by_id(&list, 102)->arrival_order == 2);

    // Invalid severity must be rejected.
    Patient invalid = {
        .id = 103,
        .name = "Test",
        .age = 20,
        .complaint = "Test complaint",
        .severity = 6
    };

    assert(patient_register(&list, invalid) == 0);
    assert(list.size == 2);



    // Remove a patient from the middle.
    assert(patient_remove_by_id(&list, 101) == 1);
    assert(patient_find_by_id(&list, 101) == NULL);
    assert(list.size == 1);

    // Remove the remaining patient (also tests head and tail).
    assert(patient_remove_by_id(&list, 102) == 1);
    assert(list.head == NULL);
    assert(list.tail == NULL);
    assert(list.size == 0);

    // Removing a nonexistent patient must fail.
    assert(patient_remove_by_id(&list, 999) == 0);

    
    patient_list_destroy(&list);
    assert(list.size == 0);
    assert(list.head == NULL);
    assert(list.tail == NULL);

    printf("All patient registry tests passed!\n");

    return 0;
}

