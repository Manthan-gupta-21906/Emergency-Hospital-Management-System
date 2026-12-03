
#include <assert.h>
#include <stdio.h>
#include "hospital.h"
#include "records.h"

int test_fail_queue_allocation = 0;

int main(void)
{
    const char *patients_file = "data/treatment_failure_test.txt";
    const char *history_file =
        "data/definitely_missing_directory_123/history.txt";

    remove(patients_file);

    Hospital hospital;
    hospital_init(&hospital);

    Patient patient = {
        .id = 501,
        .name = "Aarav",
        .age = 25,
        .complaint = "Fever",
        .severity = 5
    };

    assert(hospital_register_patient(&hospital, patient));
    assert(records_save_patients(patients_file, &hospital.patients));
    Patient treated;

    // Treatment should fail because the history directory does not exist.
    assert(!hospital_treat_next(
        &hospital, &treated, patients_file, history_file));

    // Patient must remain registered and waiting.
    Patient *found = hospital_find_patient(&hospital, 501);

    assert(found != NULL);
    assert(found->status == PATIENT_WAITING);

    // Patient must remain in the priority queue.
    assert(priority_queue_size(&hospital.emergency_queue) == 1);

    Patient next;
    assert(priority_queue_peek(&hospital.emergency_queue, &next));
    assert(next.id == 501);

    // Verify the saved patient file also retains WAITING status.
    Hospital reloaded;
    hospital_init(&reloaded);

    assert(records_load_patients(patients_file, &reloaded));

    Patient *saved = hospital_find_patient(&reloaded, 501);
    assert(saved != NULL);
    assert(saved->status == PATIENT_WAITING);

    hospital_destroy(&reloaded);
    hospital_destroy(&hospital);

    remove(patients_file);

    printf("Treatment failure test passed!\n");
    return 0;
}
