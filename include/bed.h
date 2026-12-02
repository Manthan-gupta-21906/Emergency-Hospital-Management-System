#ifndef BED_H
#define BED_H

#define MAX_WARD_LENGTH 100

typedef struct
{
    int id;
    char ward[MAX_WARD_LENGTH];
    int occupied;
    int patient_id;  // 0 means no patient assigned
} Bed;

typedef struct BedNode
{
    Bed data;
    struct BedNode *next;
} BedNode;

typedef struct
{
    BedNode *head;
    int size;
} BedList;

/* Bed registry operations */

void bed_list_init(BedList *list);
void bed_list_destroy(BedList *list);

int bed_register(BedList *list, Bed bed);
int bed_remove_by_id(BedList *list, int id);

Bed *bed_find_by_id(BedList *list, int id);
int bed_generate_next_id(const BedList *list);

#endif