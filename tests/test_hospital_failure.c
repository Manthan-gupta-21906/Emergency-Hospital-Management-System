
#include <assert.h>
#include <stdio.h>
#include "hospital.h"

int test_fail_queue_allocation = 0;

int main(void)
{
    Hospital hospital;
    hospital_init(&hospital);

    // Fill the queue to its initial capacity of 10.
    for (int i = 1; i <= 10; i++)
    {
        Patient patient = {
            .id = i,
            .name = "Test Patient",
            .age = 25,
            .complaint = "Test complaint",
            .severity = 3
        };

        assert(hospital_register_patient(&hospital, patient) == 1);
    }

    assert(hospital.patients.size == 10);
    assert(priority_queue_size(&hospital.emergency_queue) == 10);

    // Force the next queue allocation to fail.
    test_fail_queue_allocation = 1;

    Patient extra = {
        .id = 11,
        .name = "Failure Test",
        .age = 30,
        .complaint = "Allocation test",
        .severity = 5
    };

    assert(hospital_register_patient(&hospital, extra) == 0);

    // Registration must have been rolled back.
    assert(hospital_find_patient(&hospital, 11) == NULL);
    assert(hospital.patients.size == 10);
    assert(priority_queue_size(&hospital.emergency_queue) == 10);

    test_fail_queue_allocation = 0;

    hospital_destroy(&hospital);

    printf("Hospital rollback test passed!\n");
    return 0;
}
