
#include <stdlib.h>
#include "bed.h"

void bed_list_init(BedList *list)
{
    if (list == NULL)
        return;

    list->head = NULL;
    list->size = 0;
}

void bed_list_destroy(BedList *list)
{
    if (list == NULL)
        return;

    BedNode *current = list->head;

    while (current != NULL)
    {
        BedNode *next = current->next;
        free(current);
        current = next;
    }

    list->head = NULL;
    list->size = 0;
}

Bed *bed_find_by_id(BedList *list, int id)
{
    if (list == NULL)
        return NULL;

    BedNode *current = list->head;

    while (current != NULL)
    {
        if (current->data.id == id)
            return &current->data;

        current = current->next;
    }

    return NULL;
}

int bed_generate_next_id(const BedList *list)
{
    if (list == NULL)
        return 0;

    int max_id = 0;
    BedNode *current = list->head;

    while (current != NULL)
    {
        if (current->data.id > max_id)
            max_id = current->data.id;

        current = current->next;
    }

    return max_id + 1;
}

int bed_register(BedList *list, Bed bed)
{
    if (list == NULL || bed.id <= 0)
        return 0;

    if (bed_find_by_id(list, bed.id) != NULL)
        return 0;

    if (bed.occupied != 0 && bed.occupied != 1)
        return 0;

    if (bed.occupied == 0)
        bed.patient_id = 0;
    else if (bed.patient_id <= 0)
        return 0;

    BedNode *new_node = malloc(sizeof(BedNode));

    if (new_node == NULL)
        return 0;

    new_node->data = bed;
    new_node->next = list->head;
    list->head = new_node;
    list->size++;

    return 1;
}

int bed_remove_by_id(BedList *list, int id)
{
    if (list == NULL)
        return 0;

    BedNode *current = list->head;
    BedNode *previous = NULL;

    while (current != NULL)
    {
        if (current->data.id == id)
        {
            // Occupied beds cannot be removed.
            if (current->data.occupied)
                return 0;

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
