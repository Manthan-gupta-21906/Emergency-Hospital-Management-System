#include <assert.h>
#include <stdio.h>
#include "hospital.h"

int main(void)
{
    Hospital hospital;
    hospital_init(&hospital);

    Patient patient = {
        .id = 1,
        .name = "Amit",
        .age = 25,
        .complaint = "Fever",
        .severity = 3,
        .status = PATIENT_WAITING
    };

    Bed bed1 = {1, "General Ward", 0, 0};
    Bed bed2 = {2, "ICU", 0, 0};

    assert(hospital_register_patient(&hospital, patient));
    assert(hospital_register_bed(&hospital, bed1));
    assert(hospital_register_bed(&hospital, bed2));

    // Successful assignment
    assert(hospital_assign_bed(&hospital, 1, 1));

    Bed *found = bed_find_by_id(&hospital.beds, 1);
    assert(found != NULL);
    assert(found->occupied == 1);
    assert(found->patient_id == 1);

    // Reject occupied bed
    assert(!hospital_assign_bed(&hospital, 1, 1));

    // Reject assigning same patient to another bed
    assert(!hospital_assign_bed(&hospital, 2, 1));

    // Reject invalid IDs
    assert(!hospital_assign_bed(&hospital, 99, 1));
    assert(!hospital_assign_bed(&hospital, 2, 99));

    // Occupied bed cannot be removed
    assert(!hospital_remove_bed(&hospital, 1));

    // Release bed
    assert(hospital_release_bed(&hospital, 1));

    found = bed_find_by_id(&hospital.beds, 1);
    assert(found->occupied == 0);
    assert(found->patient_id == 0);

    // Release an already available bed
    assert(!hospital_release_bed(&hospital, 1));

    // Assignment after release
    assert(hospital_assign_bed(&hospital, 2, 1));

    // Remove available bed
    assert(hospital_remove_bed(&hospital, 1));

    hospital_destroy(&hospital);

    printf("All bed assignment tests passed!\n");
    return 0;
}