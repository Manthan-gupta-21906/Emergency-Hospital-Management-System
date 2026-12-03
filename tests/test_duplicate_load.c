
#include <stdio.h>
#include "records.h"

int main(void)
{
    Hospital hospital;
    hospital_init(&hospital);

    Patient original = {
        .id = 99,
        .name = "Existing",
        .age = 40,
        .complaint = "Existing record",
        .severity = 3
    };

    hospital_register_patient(&hospital, original);

    int result = records_load_patients(
        "data/duplicate_test.txt",
        &hospital
    );

    printf("Load result: %d\n", result);
    printf("Patient count: %d\n", hospital.patients.size);
    printf("Original patient preserved: %s\n",
           hospital_find_patient(&hospital, 99) != NULL ? "YES" : "NO");

    hospital_destroy(&hospital);
    return 0;
}
