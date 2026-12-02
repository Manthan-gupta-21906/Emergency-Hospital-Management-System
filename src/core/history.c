
#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <time.h>
#include "history.h"

int history_append(const char *filepath, const Patient *patient)
{
    if (filepath == NULL || patient == NULL)
        return 0;

    FILE *file = fopen(filepath, "a+");

    if (file == NULL)
        return 0;

    if (fseek(file, 0, SEEK_END) != 0)
    {
        fclose(file);
        return 0;
    }

    long file_size = ftell(file);

    if (file_size < 0)
    {
        fclose(file);
        return 0;
    }

    if (file_size == 0 &&
        fprintf(file, "patient_id|name|severity|treatment_time\n") < 0)
    {
        fclose(file);
        return 0;
    }

    time_t now = time(NULL);
    struct tm *local_time = localtime(&now);

    if (local_time == NULL)
    {
        fclose(file);
        return 0;
    }

    char time_text[MAX_TREATMENT_TIME_LENGTH];

    if (strftime(time_text, sizeof(time_text),
                 "%Y-%m-%d %H:%M:%S", local_time) == 0)
    {
        fclose(file);
        return 0;
    }

    if (strpbrk(patient->name, "|\t\r\n") != NULL)
    {
        fclose(file);
        return 0;
    }

    int success = fprintf(file, "%d|%s|%d|%s\n",
                          patient->id,
                          patient->name,
                          patient->severity,
                          time_text) >= 0;

    if (fclose(file) != 0)
        success = 0;

    return success;
}

int history_rollback(const char *filepath, long original_size)
{
    if (filepath == NULL || original_size < 0)
        return 0;

    FILE *file = fopen(filepath, "r+");

    if (file == NULL)
        return 0;

    int success = 1;

    if (fflush(file) != 0)
        success = 0;

    if (success && ftruncate(fileno(file), original_size) != 0)
        success = 0;

    if (fclose(file) != 0)
        success = 0;

    return success;
}


int history_rollback(const char *filepath, long original_size);