
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <limits.h>
#include <errno.h>
#include "records.h"

int records_load_patients(const char *filepath, Hospital *hospital)
{
    if (filepath == NULL || filepath[0] == '\0' || hospital == NULL)
        return 0;

    FILE *file = fopen(filepath, "r");

    if (file == NULL)
        return errno == ENOENT;

    Hospital temporary;
    hospital_init(&temporary);

    if (temporary.emergency_queue.patients == NULL)
    {
        fclose(file);
        hospital_destroy(&temporary);
        return 0;
    }

    char line[512];
    int first_line = 1;
    int success = 1;

    while (fgets(line, sizeof(line), file) != NULL)
    {
        if (strchr(line, '\n') == NULL && !feof(file))
        {
            success = 0;
            break;
        }

        line[strcspn(line, "\r\n")] = '\0';

        if (first_line)
        {
            first_line = 0;

            if (strcmp(line, "id|name|age|complaint|severity|status") != 0)
                success = 0;

            if (!success)
                break;

            continue;
        }

        if (line[0] == '\0')
        {
            success = 0;
            break;
        }

        char *id_text = strtok(line, "|");
        char *name = strtok(NULL, "|");
        char *age_text = strtok(NULL, "|");
        char *complaint = strtok(NULL, "|");
        char *severity_text = strtok(NULL, "|");
        char *status_text = strtok(NULL, "|");

        if (id_text == NULL || name == NULL ||
            age_text == NULL || complaint == NULL ||
            severity_text == NULL || status_text == NULL ||
            strtok(NULL, "|") != NULL)
        {
            success = 0;
            break;
        }

        char *end;
        errno = 0;
        long id = strtol(id_text, &end, 10);

        if (errno || *end != '\0' || id <= 0 || id > INT_MAX)
        {
            success = 0;
            break;
        }

        errno = 0;
        long age = strtol(age_text, &end, 10);

        if (errno || *end != '\0' || age < 0 || age > 120)
        {
            success = 0;
            break;
        }

        errno = 0;
        long severity = strtol(severity_text, &end, 10);

        if (errno || *end != '\0' || severity < 1 || severity > 5)
        {
            success = 0;
            break;
        }

        PatientStatus status;

        if (strcmp(status_text, "WAITING") == 0)
            status = PATIENT_WAITING;
        else if (strcmp(status_text, "TREATED") == 0)
            status = PATIENT_TREATED;
        else
        {
            success = 0;
            break;
        }

        if (strlen(name) >= MAX_NAME_LENGTH ||
            strlen(complaint) >= MAX_COMPLAINT_LENGTH ||
            name[0] == '\0' || complaint[0] == '\0')
        {
            success = 0;
            break;
        }

        Patient patient = {0};
        patient.id = (int)id;
        patient.age = (int)age;
        patient.severity = (int)severity;
        patient.status = status;

        strcpy(patient.name, name);
        strcpy(patient.complaint, complaint);

        if (!patient_register(&temporary.patients, patient))
        {
            success = 0;
            break;
        }

        Patient *registered =
            patient_find_by_id(&temporary.patients, patient.id);

        if (registered == NULL)
        {
            success = 0;
            break;
        }

        if (status == PATIENT_WAITING &&
            !priority_queue_enqueue(&temporary.emergency_queue, *registered))
        {
            success = 0;
            break;
        }
    }

    if (ferror(file) || first_line)
        success = 0;

    fclose(file);

    if (!success)
    {
        hospital_destroy(&temporary);
        return 0;
    }

    hospital_destroy(hospital);
    *hospital = temporary;

    return 1;
}

static int contains_invalid_delimiter(const char *text)
{
    return strpbrk(text, "|\t\r\n") != NULL;
}

int records_save_patients(const char *filepath, const PatientList *patients)
{
    if (filepath == NULL || filepath[0] == '\0' || patients == NULL)
        return 0;

    char temp_path[512];

    int path_length =
        snprintf(temp_path, sizeof(temp_path), "%s.tmp", filepath);

    if (path_length < 0 || (size_t)path_length >= sizeof(temp_path))
        return 0;

    FILE *file = fopen(temp_path, "w");

    if (file == NULL)
        return 0;

    int success = 1;

    if (fprintf(file, "id|name|age|complaint|severity|status\n") < 0)
        success = 0;

    for (PatientNode *current = patients->head;
         success && current != NULL;
         current = current->next)
    {
        Patient patient = current->data;

        if (contains_invalid_delimiter(patient.name) ||
            contains_invalid_delimiter(patient.complaint))
        {
            success = 0;
            break;
        }

        const char *status_text =
            patient.status == PATIENT_WAITING ? "WAITING" :
            patient.status == PATIENT_TREATED ? "TREATED" : NULL;

        if (status_text == NULL)
        {
            success = 0;
            break;
        }

        if (fprintf(file, "%d|%s|%d|%s|%d|%s\n",
                    patient.id,
                    patient.name,
                    patient.age,
                    patient.complaint,
                    patient.severity,
                    status_text) < 0)
        {
            success = 0;
        }
    }

    if (fclose(file) != 0)
        success = 0;

    if (!success)
    {
        remove(temp_path);
        return 0;
    }

    if (rename(temp_path, filepath) != 0)
    {
        remove(temp_path);
        return 0;
    }

    return 1;
}
