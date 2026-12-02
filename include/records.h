
#ifndef RECORDS_H
#define RECORDS_H

#include "hospital.h"

// Save all registered patients to a text file.
// Returns 1 on success, 0 on failure.
int records_save_patients(const char *filepath, const PatientList *patients);

// Load patients from a text file into the hospital.
// Returns 1 on success, 0 on failure.
int records_load_patients(const char *filepath, Hospital *hospital);

#endif
