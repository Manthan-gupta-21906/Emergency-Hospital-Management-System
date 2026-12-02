#ifndef HISTORY_H
#define HISTORY_H

#include "patient.h"

#define MAX_TREATMENT_TIME_LENGTH 30

typedef struct
{
    int patient_id;
    char patient_name[MAX_NAME_LENGTH];
    int severity;
    char treatment_time[MAX_TREATMENT_TIME_LENGTH];
} TreatmentRecord;

// Append one treatment record to the history file.
// Returns 1 on success, 0 on failure.
int history_append(const char *filepath, const Patient *patient);
int history_rollback(const char *filepath, long original_size);

#endif