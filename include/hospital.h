
#ifndef HOSPITAL_H
#define HOSPITAL_H

#include "patient.h"
#include "queue.h"

typedef struct
{
    PatientList patients;
    PriorityQueue emergency_queue;
} Hospital;

void hospital_init(Hospital *hospital);
void hospital_destroy(Hospital *hospital);

int hospital_register_patient(Hospital *hospital, Patient patient);

Patient *hospital_find_patient(Hospital *hospital, int id);
// Treat the highest-priority waiting patient.
// Returns 1 on success, 0 if no patient can be treated or saving fails.
int hospital_treat_next(
    Hospital *hospital,
    Patient *treated_patient,
    const char *patients_filepath,
    const char *history_filepath
);

#endif
