#include <assert.h>
#include <stdio.h>
#include "bed.h"

int main(void)
{
    BedList list;
    bed_list_init(&list);

    Bed b1 = {1, "General Ward", 0, 0};
    Bed b2 = {2, "ICU", 0, 0};
    Bed b3 = {3, "Emergency Ward", 1, 10};

    // Registration
    assert(bed_register(&list, b1));
    assert(bed_register(&list, b2));
    assert(bed_register(&list, b3));
    assert(list.size == 3);

    // Duplicate ID
    assert(!bed_register(&list, b1));

    // Searching
    Bed *found = bed_find_by_id(&list, 2);
    assert(found != NULL);
    assert(found->id == 2);
    assert(bed_find_by_id(&list, 99) == NULL);

    // ID generation
    assert(bed_generate_next_id(&list) == 4);

    // Occupied bed cannot be removed
    assert(!bed_remove_by_id(&list, 3));

    // Available beds can be removed
    assert(bed_remove_by_id(&list, 2));
    assert(bed_remove_by_id(&list, 1));

    assert(list.size == 1);
    assert(!bed_remove_by_id(&list, 99));

    bed_list_destroy(&list);

    assert(list.size == 0);
    assert(list.head == NULL);

    printf("All bed tests passed!\n");

    return 0;
}