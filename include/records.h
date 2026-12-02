
#ifndef RECORDS_H
#define RECORDS_H

#include "hospital.h"

// Save all registered patients to a text file.
int records_save_patients(const char *filepath, const PatientList *patients);

// Load patients from a text file into the hospital.
int records_load_patients(const char *filepath, Hospital *hospital);

// Save all registered doctors to a text file.
int records_save_doctors(const char *filepath, const DoctorList *doctors);

// Load doctors from a text file into the hospital.
int records_load_doctors(const char *filepath, Hospital *hospital);

int records_save_beds(const char *filepath, const BedList *beds);
int records_load_beds(const char *filepath, Hospital *hospital);

#endif
