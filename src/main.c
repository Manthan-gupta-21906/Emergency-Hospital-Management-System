#include <gtk/gtk.h>
#include <stdio.h>

#include "app.h"
#include "hospital.h"
#include "records.h"

#define PATIENTS_FILE "data/patients.txt"
#define HISTORY_FILE "data/history.txt"
#define BEDS_FILE "data/beds.txt"

int main(int argc, char **argv)
{
    GtkApplication *app;
    Hospital hospital;
    int status;

    // Initialize hospital data structures.
    hospital_init(&hospital);

    // Restore saved patient records.
    if (!records_load_patients(PATIENTS_FILE, &hospital))
    {
        fprintf(stderr, "Error: Could not load patient records.\n");
        hospital_destroy(&hospital);
        return 1;
    }

    printf("Loaded %d patient(s).\n", hospital.patients.size);

    app = gtk_application_new(
        "com.ehms.hospital",
        G_APPLICATION_DEFAULT_FLAGS
    );

    // Share the hospital instance with the GTK interface.
    AppState state = {
    .hospital = &hospital,
    .patients_filepath = PATIENTS_FILE,
    .history_filepath = HISTORY_FILE,
    .beds_filepath = BEDS_FILE
};

    g_signal_connect(
        app,
        "activate",
        G_CALLBACK(app_activate),
        &state
    );

    status = g_application_run(G_APPLICATION(app), argc, argv);

    // Save patient records after the application exits.
    if (!records_save_patients(PATIENTS_FILE, &hospital.patients))
    {
        fprintf(stderr, "Error: Could not save patient records.\n");
        status = 1;
    }

    hospital_destroy(&hospital);
    g_object_unref(app);

    return status;
}
