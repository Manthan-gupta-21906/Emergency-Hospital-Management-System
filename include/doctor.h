#ifndef DOCTOR_H
#define DOCTOR_H

#define MAX_DOCTOR_NAME_LENGTH 100
#define MAX_SPECIALIZATION_LENGTH 100

typedef struct
{
    int id;
    char name[MAX_DOCTOR_NAME_LENGTH];
    char specialization[MAX_SPECIALIZATION_LENGTH];
    int available;
} Doctor;

typedef struct DoctorNode
{
    Doctor data;
    struct DoctorNode *next;
} DoctorNode;

typedef struct
{
    DoctorNode *head;
    int size;
} DoctorList;

/* Doctor registry operations */

void doctor_list_init(DoctorList *list);
void doctor_list_destroy(DoctorList *list);

int doctor_register(DoctorList *list, Doctor doctor);
int doctor_remove_by_id(DoctorList *list, int id);

Doctor *doctor_find_by_id(DoctorList *list, int id);
int doctor_generate_next_id(const DoctorList *list);

#endif