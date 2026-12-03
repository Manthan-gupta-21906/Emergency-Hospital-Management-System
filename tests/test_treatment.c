
#include <assert.h>
#include <stdio.h>
#include <string.h>
#include "hospital.h"
#include "records.h"

int main(void)
{
    Hospital hospital;
    hospital_init(&hospital);

    Patient p1 = {
        .id = 301,
        .name = "Aarav",
        .age = 25,
        .complaint = "Fever",
        .severity = 3
    };

    Patient p2 = {
        .id = 302,
        .name = "Riya",
        .age = 30,
        .complaint = "Chest pain",
        .severity = 5
    };

    Patient p3 = {
        .id = 303,
        .name = "Kabir",
        .age = 28,
        .complaint = "Injury",
        .severity = 5
    };

    assert(hospital_register_patient(&hospital, p1));
    assert(hospital_register_patient(&hospital, p2));
    assert(hospital_register_patient(&hospital, p3));

    Patient treated;

    // Highest severity, then FIFO.
    assert(hospital_treat_next(
        &hospital, &treated,
        "data/treatment_test_patients.txt",
        "data/treatment_test_history.txt"));

    assert(treated.id == 302);
    assert(treated.status == PATIENT_TREATED);

    // Patient remains in the master registry.
    Patient *found = hospital_find_patient(&hospital, 302);
    assert(found != NULL);
    assert(found->status == PATIENT_TREATED);

    // Treated patient is removed from the waiting queue.
    assert(priority_queue_size(&hospital.emergency_queue) == 2);

    assert(hospital_treat_next(
        &hospital, &treated,
        "data/treatment_test_patients.txt",
        "data/treatment_test_history.txt"));

    // Kabir arrived after Riya, so he is treated second.
    assert(treated.id == 303);

    // Aarav is now next.
    assert(hospital_treat_next(
        &hospital, &treated,
        "data/treatment_test_patients.txt",
        "data/treatment_test_history.txt"));

    assert(treated.id == 301);

    // No patients should remain waiting.
    assert(priority_queue_is_empty(&hospital.emergency_queue));

    // All three records should remain in the registry.
    assert(hospital.patients.size == 3);

    hospital_destroy(&hospital);

    remove("data/treatment_test_patients.txt");
    remove("data/treatment_test_patients.txt.tmp");
    remove("data/treatment_test_history.txt");

    printf("Treatment tests passed!\n");
    return 0;
}
