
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

// A node in the patient linked list.
typedef struct PatientNode
{
    Patient data;
    struct PatientNode *next;
} PatientNode;

// Master patient registry.
typedef struct
{
    PatientNode *head;
    PatientNode *tail;
    int size;
    unsigned long next_arrival_order;
} PatientList;

// Registry operations.

void patient_list_init(PatientList *list);
void patient_list_destroy(PatientList *list);
int patient_register(PatientList *list, Patient patient);
int patient_remove_by_id(PatientList *list, int id);
Patient *patient_find_by_id(PatientList *list, int id);

#endif
