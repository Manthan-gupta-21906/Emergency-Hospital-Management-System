#ifndef PATIENT_H
#define PATIENT_H

#define MAX_NAME_LENGTH 100
#define MAX_COMPLAINT_LENGTH 200

typedef struct
{
    int id;
    char name[MAX_NAME_LENGTH];
    int age;
    char complaint[MAX_COMPLAINT_LENGTH];
    int severity;          // 1 = Low, 5 = Critical
    unsigned long arrival_order;
} Patient;

#endif