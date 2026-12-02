
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <limits.h>
#include <errno.h>

#include "records.h"

/* Check whether text contains characters that break the file format. */
static int contains_invalid_delimiter(const char *text)
{
    if (text == NULL)
        return 1;

    return strpbrk(text, "|\t\r\n") != NULL;
}

/* Load patients from a file. */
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

/* Save patients to a file using temporary-file replacement. */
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

/* Load doctors from a file into the hospital. */
int records_load_doctors(const char *filepath, Hospital *hospital)
{
    if (filepath == NULL || filepath[0] == '\0' || hospital == NULL)
        return 0;

    FILE *file = fopen(filepath, "r");

    if (file == NULL)
        return errno == ENOENT;

    DoctorList temporary;
    doctor_list_init(&temporary);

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

            if (strcmp(line, "id|name|specialization|available") != 0)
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
        char *specialization = strtok(NULL, "|");
        char *available_text = strtok(NULL, "|");

        if (id_text == NULL || name == NULL ||
            specialization == NULL || available_text == NULL ||
            strtok(NULL, "|") != NULL)
        {
            success = 0;
            break;
        }

        char *end;

        errno = 0;
        long id = strtol(id_text, &end, 10);

        if (errno || end == id_text || *end != '\0' ||
            id <= 0 || id > INT_MAX)
        {
            success = 0;
            break;
        }

        errno = 0;
        long available = strtol(available_text, &end, 10);

        if (errno || end == available_text || *end != '\0' ||
            (available != 0 && available != 1))
        {
            success = 0;
            break;
        }

        if (name[0] == '\0' || specialization[0] == '\0' ||
            strlen(name) >= MAX_DOCTOR_NAME_LENGTH ||
            strlen(specialization) >= MAX_SPECIALIZATION_LENGTH)
        {
            success = 0;
            break;
        }

        Doctor doctor = {0};

        doctor.id = (int)id;
        doctor.available = (int)available;

        strcpy(doctor.name, name);
        strcpy(doctor.specialization, specialization);

        if (!doctor_register(&temporary, doctor))
{
    fprintf(stderr, "Doctor load failed: duplicate ID or memory allocation failure (ID: %d)\n",
            doctor.id);
    success = 0;
    break;
}
    }

    if (ferror(file) || first_line)
        success = 0;

    fclose(file);

    if (!success)
{
    fprintf(stderr, "Doctor file loading failed. Check header, record format, and field values.\n");
    doctor_list_destroy(&temporary);
    return 0;
}

    doctor_list_destroy(&hospital->doctors);
    hospital->doctors = temporary;

    return 1;
}

/* Save doctors to a file using temporary-file replacement. */
int records_save_doctors(const char *filepath, const DoctorList *doctors)
{
    if (filepath == NULL || filepath[0] == '\0' || doctors == NULL)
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

    if (fprintf(file, "id|name|specialization|available\n") < 0)
        success = 0;

    for (DoctorNode *current = doctors->head;
         success && current != NULL;
         current = current->next)
    {
        Doctor doctor = current->data;

        if (doctor.id <= 0 ||
            (doctor.available != 0 && doctor.available != 1) ||
            doctor.name[0] == '\0' ||
            doctor.specialization[0] == '\0' ||
            contains_invalid_delimiter(doctor.name) ||
            contains_invalid_delimiter(doctor.specialization))
        {
            success = 0;
            break;
        }

        if (fprintf(file, "%d|%s|%s|%d\n",
                    doctor.id,
                    doctor.name,
                    doctor.specialization,
                    doctor.available) < 0)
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


int records_save_beds(const char *filepath, const BedList *beds)
{
    if (filepath == NULL || filepath[0] == '\0' || beds == NULL)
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

    if (fprintf(file, "id|ward|occupied|patient_id\n") < 0)
        success = 0;

    for (BedNode *current = beds->head;
         success && current != NULL;
         current = current->next)
    {
        Bed bed = current->data;

        if (bed.id <= 0 ||
            (bed.occupied != 0 && bed.occupied != 1) ||
            bed.ward[0] == '\0' ||
            contains_invalid_delimiter(bed.ward) ||
            (bed.occupied && bed.patient_id <= 0) ||
            (!bed.occupied && bed.patient_id != 0))
        {
            success = 0;
            break;
        }

        if (fprintf(file, "%d|%s|%d|%d\n",
                    bed.id,
                    bed.ward,
                    bed.occupied,
                    bed.patient_id) < 0)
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


int records_load_beds(const char *filepath, Hospital *hospital)
{
    if (filepath == NULL || filepath[0] == '\0' || hospital == NULL)
        return 0;

    FILE *file = fopen(filepath, "r");

    if (file == NULL)
        return errno == ENOENT;

    char line[512];

    if (fgets(line, sizeof(line), file) == NULL)
    {
        fclose(file);
        return 0;
    }

    line[strcspn(line, "\r\n")] = '\0';

    if (strcmp(line, "id|ward|occupied|patient_id") != 0)
    {
        fclose(file);
        return 0;
    }

    BedList temp_beds;
    bed_list_init(&temp_beds);

    int success = 1;

    while (fgets(line, sizeof(line), file) != NULL)
    {
        if (strchr(line, '\n') == NULL && !feof(file))
        {
            success = 0;
            break;
        }

        line[strcspn(line, "\r\n")] = '\0';

        if (line[0] == '\0')
        {
            success = 0;
            break;
        }

        char *id_text = strtok(line, "|");
        char *ward = strtok(NULL, "|");
        char *occupied_text = strtok(NULL, "|");
        char *patient_id_text = strtok(NULL, "|");

        if (id_text == NULL || ward == NULL ||
            occupied_text == NULL || patient_id_text == NULL ||
            strtok(NULL, "|") != NULL)
        {
            success = 0;
            break;
        }

        char *end;

        long id = strtol(id_text, &end, 10);
        if (*id_text == '\0' || *end != '\0' || id <= 0 || id > INT_MAX)
        {
            success = 0;
            break;
        }

        long occupied = strtol(occupied_text, &end, 10);
        if (*occupied_text == '\0' || *end != '\0' ||
            (occupied != 0 && occupied != 1))
        {
            success = 0;
            break;
        }

        long patient_id = strtol(patient_id_text, &end, 10);
        if (*patient_id_text == '\0' || *end != '\0' ||
            patient_id < 0 || patient_id > INT_MAX)
        {
            success = 0;
            break;
        }

        if (ward[0] == '\0' ||
            strlen(ward) >= MAX_WARD_LENGTH ||
            contains_invalid_delimiter(ward))
        {
            success = 0;
            break;
        }

        if ((occupied && patient_id <= 0) ||
            (!occupied && patient_id != 0))
        {
            success = 0;
            break;
        }

        if (occupied)
        {
            Patient *patient = patient_find_by_id(
                &hospital->patients, (int)patient_id);

            if (patient == NULL || patient->status != PATIENT_WAITING)
            {
                success = 0;
                break;
            }

            BedNode *current = temp_beds.head;

            while (current != NULL)
            {
                if (current->data.occupied &&
                    current->data.patient_id == patient_id)
                {
                    success = 0;
                    break;
                }

                current = current->next;
            }

            if (!success)
                break;
        }

        Bed bed = {
            .id = (int)id,
            .occupied = (int)occupied,
            .patient_id = (int)patient_id
        };

        snprintf(bed.ward, sizeof(bed.ward), "%s", ward);

        if (!bed_register(&temp_beds, bed))
        {
            success = 0;
            break;
        }
    }

    if (ferror(file))
        success = 0;

    if (fclose(file) != 0)
        success = 0;

    if (!success)
    {
        bed_list_destroy(&temp_beds);
        return 0;
    }

    bed_list_destroy(&hospital->beds);
    hospital->beds = temp_beds;

    return 1;
}
