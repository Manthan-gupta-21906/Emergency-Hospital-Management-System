
#include <stdio.h>
#include <string.h>
#include "records.h"

int main(void)
{
    Hospital original;
    Hospital restored;

    hospital_init(&original);
    hospital_init(&restored);

    Patient first = {
        .id = 1,
        .name = "Aarav",
        .age = 25,
        .complaint = "Chest pain",
        .severity = 5
    };

    Patient second = {
        .id = 2,
        .name = "Riya",
        .age = 30,
        .complaint = "Fever",
        .severity = 2
    };

    if (!hospital_register_patient(&original, first) ||
        !hospital_register_patient(&original, second))
    {
        printf("FAIL: Could not register test patients.\n");
        hospital_destroy(&original);
        hospital_destroy(&restored);
        return 1;
    }

    if (!records_save_patients("data/test_patients.txt",
                               &original.patients))
    {
        printf("FAIL: Saving patients failed.\n");
        hospital_destroy(&original);
        hospital_destroy(&restored);
        return 1;
    }

    if (!records_load_patients("data/test_patients.txt", &restored))
    {
        printf("FAIL: Loading patients failed.\n");
        hospital_destroy(&original);
        hospital_destroy(&restored);
        return 1;
    }

    Patient highest_priority;

    if (restored.patients.size != 2 ||
        priority_queue_size(&restored.emergency_queue) != 2 ||
        !priority_queue_peek(&restored.emergency_queue, &highest_priority))
    {
        printf("FAIL: Restored data is incomplete.\n");
        hospital_destroy(&original);
        hospital_destroy(&restored);
        return 1;
    }

    printf("PASS: Saved and restored 2 patients.\n");
    printf("Restored queue size: %d\n",
           priority_queue_size(&restored.emergency_queue));
    printf("Highest priority patient: %s (severity %d)\n",
           highest_priority.name, highest_priority.severity);

    hospital_destroy(&original);
    hospital_destroy(&restored);
    return 0;
}
