#include <stdlib.h>
#include "doctor.h"

/* Initialize an empty doctor list */
void doctor_list_init(DoctorList *list)
{
    if (list == NULL)
        return;

    list->head = NULL;
    list->size = 0;
}

/* Free all nodes in the doctor list */
void doctor_list_destroy(DoctorList *list)
{
    if (list == NULL)
        return;

    DoctorNode *current = list->head;

    while (current != NULL)
    {
        DoctorNode *next = current->next;
        free(current);
        current = next;
    }

    list->head = NULL;
    list->size = 0;
}

/* Find a doctor using their ID */
Doctor *doctor_find_by_id(DoctorList *list, int id)
{
    if (list == NULL)
        return NULL;

    DoctorNode *current = list->head;

    while (current != NULL)
    {
        if (current->data.id == id)
            return &current->data;

        current = current->next;
    }

    return NULL;
}

/* Generate the next available doctor ID */
int doctor_generate_next_id(const DoctorList *list)
{
    if (list == NULL)
        return 0;

    int max_id = 0;
    DoctorNode *current = list->head;

    while (current != NULL)
    {
        if (current->data.id > max_id)
            max_id = current->data.id;

        current = current->next;
    }

    return max_id + 1;
}

/* Register a new doctor */
int doctor_register(DoctorList *list, Doctor doctor)
{
    if (list == NULL || doctor.id <= 0)
        return 0;

    if (doctor_find_by_id(list, doctor.id) != NULL)
        return 0;

    DoctorNode *new_node = malloc(sizeof(DoctorNode));

    if (new_node == NULL)
        return 0;

    new_node->data = doctor;
    new_node->next = NULL;

    /* Insert at the beginning of the list */
    new_node->next = list->head;
    list->head = new_node;

    list->size++;

    return 1;
}

/* Remove a doctor using their ID */
int doctor_remove_by_id(DoctorList *list, int id)
{
    if (list == NULL)
        return 0;

    DoctorNode *current = list->head;
    DoctorNode *previous = NULL;

    while (current != NULL)
    {
        if (current->data.id == id)
        {
            if (previous == NULL)
                list->head = current->next;
            else
                previous->next = current->next;

            free(current);
            list->size--;

            return 1;
        }

        previous = current;
        current = current->next;
    }

    return 0;
}