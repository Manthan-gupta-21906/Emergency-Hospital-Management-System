
#include <stdio.h>
#include "records.h"

int main(void)
{
    Hospital hospital;
    hospital_init(&hospital);

    // Register an existing patient.
    Patient original = {
        .id = 99,
        .name = "Existing",
        .age = 40,
        .complaint = "Existing record",
        .severity = 3
    };

    if (!hospital_register_patient(&hospital, original))
        return 1;

    // Create a file containing one valid and one invalid record.
    FILE *file = fopen("data/invalid_test.txt", "w");

    if (file == NULL)
        return 1;

    fprintf(file, "id|name|age|complaint|severity\n");
    fprintf(file, "1|Aarav|25|Chest pain|5\n");
    fprintf(file, "2|Riya|30|Fever|7\n");
    fclose(file);

    int result = records_load_patients(
        "data/invalid_test.txt",
        &hospital
    );

    printf("Load result: %d\n", result);
    printf("Patient count: %d\n", hospital.patients.size);

    Patient *saved = hospital_find_patient(&hospital, 99);

    printf("Original patient preserved: %s\n",
           saved != NULL ? "YES" : "NO");

    printf("Partially loaded patient exists: %s\n",
           hospital_find_patient(&hospital, 1) != NULL ? "YES" : "NO");

    hospital_destroy(&hospital);
    remove("data/invalid_test.txt");

    return 0;
}
