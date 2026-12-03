
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include "hospital.h"
#include "records.h"

int main(void)
{
    const char *patients_file = "data/treatment_persistence_test.txt";
    const char *history_file = "data/treatment_persistence_history.txt";

    remove(patients_file);
    remove(history_file);

    // First application session.
    Hospital hospital;
    hospital_init(&hospital);

    Patient p1 = {
        .id = 401,
        .name = "Aarav",
        .age = 25,
        .complaint = "Fever",
        .severity = 3
    };

    Patient p2 = {
        .id = 402,
        .name = "Riya",
        .age = 30,
        .complaint = "Chest pain",
        .severity = 5
    };

    assert(hospital_register_patient(&hospital, p1));
    assert(hospital_register_patient(&hospital, p2));

    Patient treated;

    // Treat the critical patient.
    assert(hospital_treat_next(
        &hospital, &treated, patients_file, history_file));

    assert(treated.id == 402);
    assert(treated.status == PATIENT_TREATED);

    // Save the remaining patient registry.
    assert(records_save_patients(patients_file, &hospital.patients));

    hospital_destroy(&hospital);

    // Simulate application restart.
    Hospital restarted;
    hospital_init(&restarted);

    assert(records_load_patients(patients_file, &restarted));

    // Both patients should still exist in the registry.
    assert(restarted.patients.size == 2);

    Patient *treated_patient = hospital_find_patient(&restarted, 402);
    Patient *waiting_patient = hospital_find_patient(&restarted, 401);

    assert(treated_patient != NULL);
    assert(waiting_patient != NULL);

    // The treated patient must remain treated.
    assert(treated_patient->status == PATIENT_TREATED);

    // Only the waiting patient should be in the priority queue.
    assert(priority_queue_size(&restarted.emergency_queue) == 1);

    Patient next;
    assert(priority_queue_peek(&restarted.emergency_queue, &next));
    assert(next.id == 401);

    hospital_destroy(&restarted);

    remove(patients_file);
    remove(history_file);

    printf("Treatment persistence test passed!\n");
    return 0;
}
