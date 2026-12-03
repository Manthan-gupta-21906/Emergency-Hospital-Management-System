#include <assert.h>
#include <stdio.h>
#include "doctor.h"

int main(void)
{
    DoctorList list;
    doctor_list_init(&list);

    Doctor d1 = {1, "Amit", "Cardiology", 1};
    Doctor d2 = {2, "Neha", "Neurology", 1};
    Doctor d3 = {3, "Rahul", "General Medicine", 0};

    /* Registration */
    assert(doctor_register(&list, d1));
    assert(doctor_register(&list, d2));
    assert(doctor_register(&list, d3));
    assert(list.size == 3);

    /* Duplicate ID must fail */
    assert(!doctor_register(&list, d1));

    /* Search */
    Doctor *found = doctor_find_by_id(&list, 2);
    assert(found != NULL);
    assert(found->id == 2);

    assert(doctor_find_by_id(&list, 99) == NULL);

    /* ID generation */
    assert(doctor_generate_next_id(&list) == 4);

    /* Remove middle, head, and last remaining node */
    assert(doctor_remove_by_id(&list, 2));
    assert(doctor_remove_by_id(&list, 3));
    assert(doctor_remove_by_id(&list, 1));

    assert(list.size == 0);
    assert(list.head == NULL);

    /* Removing nonexistent doctor must fail */
    assert(!doctor_remove_by_id(&list, 1));

    doctor_list_destroy(&list);

    printf("All doctor tests passed!\n");
    return 0;
}