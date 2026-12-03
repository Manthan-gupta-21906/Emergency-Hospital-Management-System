
#include <assert.h>
#include <stdio.h>
#include <string.h>
#include "records.h"

static void write_test_file(const char *content)
{
    FILE *file = fopen("data/invalid_beds.txt", "w");
    assert(file != NULL);

    fputs(content, file);
    fclose(file);
}

static void assert_load_fails_without_changing_beds(Hospital *hospital)
{
    Bed *existing = bed_find_by_id(&hospital->beds, 1);
    assert(existing != NULL);

    assert(!records_load_beds("data/invalid_beds.txt", hospital));

    // Existing registry must remain unchanged.
    assert(hospital->beds.size == 1);

    existing = bed_find_by_id(&hospital->beds, 1);
    assert(existing != NULL);
    assert(existing->occupied == 0);
    assert(existing->patient_id == 0);
}

int main(void)
{
    Hospital hospital;
    hospital_init(&hospital);

    Patient p1 = {
        .id = 10,
        .name = "Amit",
        .age = 25,
        .complaint = "Fever",
        .severity = 3,
        .status = PATIENT_WAITING
    };

    Patient p2 = {
        .id = 20,
        .name = "Neha",
        .age = 30,
        .complaint = "Injury",
        .severity = 4,
        .status = PATIENT_WAITING
    };

    Patient p3 = {
        .id = 30,
        .name = "Rahul",
        .age = 40,
        .complaint = "Treated case",
        .severity = 2,
        .status = PATIENT_TREATED
    };

    assert(hospital_register_patient(&hospital, p1));
    assert(hospital_register_patient(&hospital, p2));
    assert(hospital_register_patient(&hospital, p3));

    Bed existing_bed = {1, "General Ward", 0, 0};
    assert(bed_register(&hospital.beds, existing_bed));

    // 1. Duplicate bed IDs
    write_test_file(
        "id|ward|occupied|patient_id\n"
        "1|General Ward|0|0\n"
        "1|ICU|0|0\n"
    );
    assert_load_fails_without_changing_beds(&hospital);

    // 2. Occupied bed references nonexistent patient
    write_test_file(
        "id|ward|occupied|patient_id\n"
        "2|ICU|1|999\n"
    );
    assert_load_fails_without_changing_beds(&hospital);

    // 3. Same patient assigned to two beds
    write_test_file(
        "id|ward|occupied|patient_id\n"
        "2|ICU|1|10\n"
        "3|Emergency Ward|1|10\n"
    );
    assert_load_fails_without_changing_beds(&hospital);


    // 5. Invalid occupancy value
    write_test_file(
        "id|ward|occupied|patient_id\n"
        "2|ICU|2|10\n"
    );
    assert_load_fails_without_changing_beds(&hospital);

    // 6. Available bed has nonzero patient ID
    write_test_file(
        "id|ward|occupied|patient_id\n"
        "2|ICU|0|10\n"
    );
    assert_load_fails_without_changing_beds(&hospital);

    remove("data/invalid_beds.txt");
    hospital_destroy(&hospital);

    printf("All invalid bed storage tests passed!\n");
    return 0;
}
