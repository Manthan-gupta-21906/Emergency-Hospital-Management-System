#include <assert.h>
#include <stdio.h>
#include "records.h"

int main(void)
{
    Hospital hospital;
    hospital_init(&hospital);

    Patient patient = {
        .id = 10,
        .name = "Amit",
        .age = 25,
        .complaint = "Fever",
        .severity = 3,
        .status = PATIENT_WAITING
    };

    assert(hospital_register_patient(&hospital, patient));

    Bed b1 = {1, "General Ward", 1, 10};
    Bed b2 = {2, "ICU", 0, 0};

    assert(bed_register(&hospital.beds, b1));
    assert(bed_register(&hospital.beds, b2));

    // Save beds
    assert(records_save_beds("data/test_beds.txt", &hospital.beds));

    // Clear current bed registry
    bed_list_destroy(&hospital.beds);
    bed_list_init(&hospital.beds);

    assert(hospital.beds.size == 0);

    // Load beds
    assert(records_load_beds("data/test_beds.txt", &hospital));

    assert(hospital.beds.size == 2);

    Bed *loaded = bed_find_by_id(&hospital.beds, 1);
    assert(loaded != NULL);
    assert(loaded->occupied == 1);
    assert(loaded->patient_id == 10);

    loaded = bed_find_by_id(&hospital.beds, 2);
    assert(loaded != NULL);
    assert(loaded->occupied == 0);
    assert(loaded->patient_id == 0);

    bed_list_destroy(&hospital.beds);
    remove("data/test_beds.txt");

    hospital_destroy(&hospital);

    printf("All bed storage tests passed!\n");

    return 0;
}