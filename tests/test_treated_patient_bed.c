
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>

#include "hospital.h"
#include "records.h"

int main(void)
{
    const char *patients_file = "data/treated_bed_patients_test.txt";
    const char *history_file = "data/treated_bed_history_test.txt";
    const char *beds_file = "data/treated_bed_test.txt";

    remove(patients_file);
    remove(history_file);
    remove(beds_file);

    /* First application session. */
    Hospital hospital;
    hospital_init(&hospital);

    Patient patient = {
        .id = 501,
        .name = "Rahul",
        .age = 35,
        .complaint = "Severe fever",
        .severity = 5
    };

    assert(hospital_register_patient(&hospital, patient));
   

    /* Register a bed and assign the patient. */
    Bed bed = {1, "General Ward", 0, 0};
    assert(hospital_register_bed(&hospital, bed));
    assert(hospital_assign_bed(&hospital, 1, 501));

    /* Treat the patient. */
    Patient treated;
    assert(hospital_treat_next(
        &hospital, &treated, patients_file, history_file));

    assert(treated.id == 501);
    assert(treated.status == PATIENT_TREATED);

    /* The patient should still occupy the bed. */
    Bed *assigned = bed_find_by_id(&hospital.beds, 1);
    assert(assigned != NULL);
    assert(assigned->occupied == 1);
    assert(assigned->patient_id == 501);

    assert(records_save_beds(beds_file, &hospital.beds));

    hospital_destroy(&hospital);

    /* Simulate application restart. */
    Hospital restarted;
    hospital_init(&restarted);

    /* Patient records must load before bed records. */
    assert(records_load_patients(patients_file, &restarted));
    assert(records_load_beds(beds_file, &restarted));

    Patient *loaded_patient = hospital_find_patient(&restarted, 501);
    assert(loaded_patient != NULL);
    assert(loaded_patient->status == PATIENT_TREATED);

    Bed *loaded_bed = bed_find_by_id(&restarted.beds, 1);
    assert(loaded_bed != NULL);
    assert(loaded_bed->occupied == 1);
    assert(loaded_bed->patient_id == 501);

    hospital_destroy(&restarted);

    remove(patients_file);
    remove(history_file);
    remove(beds_file);

    printf("Treated patient bed persistence test passed!\n");

    return 0;
}
