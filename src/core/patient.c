#include <limits.h>
#include <stdlib.h>
#include <string.h>
#include "patient.h"

void patient_list_init(PatientList *list)
{
    if (list == NULL)
        return;

    list->head = NULL;
    list->tail = NULL;
    list->size = 0;
    list->next_arrival_order = 1;
}

void patient_list_destroy(PatientList *list)
{
    if (list == NULL)
        return;

    PatientNode *current = list->head;

    while (current != NULL)
    {
        PatientNode *next = current->next;
        free(current);
        current = next;
    }

    patient_list_init(list);
}

Patient *patient_find_by_id(PatientList *list, int id)
{
    if (list == NULL)
        return NULL;

    PatientNode *current = list->head;

    while (current != NULL)
    {
        if (current->data.id == id)
            return &current->data;

        current = current->next;
    }

    return NULL;
}


int patient_remove_by_id(PatientList *list, int id)
{
    if (list == NULL || list->head == NULL)
        return 0;

    PatientNode *current = list->head;
    PatientNode *previous = NULL;

    // Search for the patient.
    while (current != NULL && current->data.id != id)
    {
        previous = current;
        current = current->next;
    }

    // Patient not found.
    if (current == NULL)
        return 0;

    // Removing the head node.
    if (previous == NULL)
        list->head = current->next;
    else
        previous->next = current->next;

    // If the tail was removed, update the tail pointer.
    if (current == list->tail)
        list->tail = previous;

    free(current);
    list->size--;

    return 1;
}

int patient_register(PatientList *list, Patient patient)
{
    if (list == NULL)
        return 0;

    // Validate patient details.
    if (patient.id <= 0 ||
        patient.age < 0 || patient.age > 120 ||
        patient.severity < 1 || patient.severity > 5 ||
        patient.name[0] == '\0' ||
        patient.complaint[0] == '\0')
        return 0;

    // Prevent duplicate patient IDs.
    if (patient_find_by_id(list, patient.id) != NULL)
        return 0;

    PatientNode *new_node = malloc(sizeof(PatientNode));

    if (new_node == NULL)
        return 0;

    patient.arrival_order = list->next_arrival_order++;
    

    new_node->data = patient;
    new_node->next = NULL;

    if (list->head == NULL)
        list->head = new_node;
    else
        list->tail->next = new_node;

    list->tail = new_node;
    list->size++;

    return 1;
}

int patient_generate_next_id(const PatientList *list)
{
    int max_id = 0;

    if (list == NULL)
        return -1;

    PatientNode *current = list->head;

    while (current != NULL)
    {
        if (current->data.id > max_id)
            max_id = current->data.id;

        current = current->next;
    }

    if (max_id == INT_MAX)
        return -1;

    return max_id + 1;
}