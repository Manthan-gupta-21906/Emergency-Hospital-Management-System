#include <stddef.h>
#include "hospital.h"

void hospital_init(Hospital *hospital)
{
    if (hospital == NULL)
        return;

    patient_list_init(&hospital->patients);
    priority_queue_init(&hospital->emergency_queue);
}

void hospital_destroy(Hospital *hospital)
{
    if (hospital == NULL)
        return;

    priority_queue_destroy(&hospital->emergency_queue);
    patient_list_destroy(&hospital->patients);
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
