#include <stddef.h>
#include <stdio.h>
#include "hospital.h"
#include "records.h"
#include "history.h"


void hospital_init(Hospital *hospital)
{
    if (hospital == NULL)
        return;

    patient_list_init(&hospital->patients);
    priority_queue_init(&hospital->emergency_queue);
    doctor_list_init(&hospital->doctors);
}

void hospital_destroy(Hospital *hospital)
{
    if (hospital == NULL)
        return;

    priority_queue_destroy(&hospital->emergency_queue);
    patient_list_destroy(&hospital->patients);
    doctor_list_destroy(&hospital->doctors);
}

int hospital_register_patient(Hospital *hospital, Patient patient)
{
    if (hospital == NULL)
        return 0;

    // Register the master patient record.
    if (!patient_register(&hospital->patients, patient))
        return 0;

    // Retrieve the registered record with its assigned arrival order.
    Patient *registered =
        patient_find_by_id(&hospital->patients, patient.id);

    if (registered == NULL){
    patient_remove_by_id(&hospital->patients, patient.id);
    return 0;
    }

    // Add a copy to the emergency priority queue.
    if (!priority_queue_enqueue(&hospital->emergency_queue, *registered))
    {
        patient_remove_by_id(&hospital->patients, patient.id);
        return 0;
    }

    return 1;
}

Patient *hospital_find_patient(Hospital *hospital, int id)
{
    if (hospital == NULL)
        return NULL;

    return patient_find_by_id(&hospital->patients, id);
}



int hospital_treat_next(
    Hospital *hospital,
    Patient *treated_patient,
    const char *patients_filepath,
    const char *history_filepath)
{
    if (hospital == NULL || treated_patient == NULL ||
        patients_filepath == NULL || history_filepath == NULL)
        return 0;

    Patient next_patient;

    if (!priority_queue_peek(&hospital->emergency_queue, &next_patient))
        return 0;

    Patient *registered =
        patient_find_by_id(&hospital->patients, next_patient.id);

    if (registered == NULL || registered->status != PATIENT_WAITING)
        return 0;

    // Record the history file's original size.
    FILE *history_file = fopen(history_filepath, "a+");

    if (history_file == NULL)
        return 0;

    if (fseek(history_file, 0, SEEK_END) != 0)
    {
        fclose(history_file);
        return 0;
    }

    long original_history_size = ftell(history_file);

    if (original_history_size < 0)
    {
        fclose(history_file);
        return 0;
    }

    if (fclose(history_file) != 0)
        return 0;

    PatientStatus old_status = registered->status;
    registered->status = PATIENT_TREATED;

    // Append treatment history first.
    if (!history_append(history_filepath, registered))
    {
        registered->status = old_status;
        return 0;
    }

    // Save the updated patient registry.
    if (!records_save_patients(patients_filepath, &hospital->patients))
    {
        registered->status = old_status;

        // Remove the history entry if patient saving failed.
        history_rollback(history_filepath, original_history_size);

        return 0;
    }

    // Remove the treated patient from the waiting queue.
    Patient dequeued_patient;

    if (!priority_queue_dequeue(
            &hospital->emergency_queue, &dequeued_patient))
    {
        registered->status = old_status;
        records_save_patients(patients_filepath, &hospital->patients);
        history_rollback(history_filepath, original_history_size);
        return 0;
    }

    *treated_patient = *registered;

    return 1;
}


int hospital_register_doctor(Hospital *hospital, Doctor doctor)
{
    if (hospital == NULL)
        return 0;

    return doctor_register(&hospital->doctors, doctor);
}

Doctor *hospital_find_doctor(Hospital *hospital, int id)
{
    if (hospital == NULL)
        return NULL;

    return doctor_find_by_id(&hospital->doctors, id);
}

int hospital_remove_doctor(Hospital *hospital, int id)
{
    if (hospital == NULL)
        return 0;

    return doctor_remove_by_id(&hospital->doctors, id);
}