
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "patient_ui.h"
#include "patient.h"
#include "hospital.h"
#include "records.h"

typedef struct
{
    AppState *app_state;
    GtkWidget *id_entry;
    GtkWidget *name_entry;
    GtkWidget *age_entry;
    GtkWidget *complaint_entry;
    GtkWidget *severity_dropdown;
    GtkWidget *status_label;
} PatientForm;

static void on_register_clicked(GtkButton *button, gpointer user_data);

static GtkWidget *create_form_row(
    const char *label_text,
    GtkWidget *input)
{
    GtkWidget *row = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 12);
    GtkWidget *label = gtk_label_new(label_text);

    gtk_widget_set_size_request(label, 120, -1);
    gtk_widget_set_halign(label, GTK_ALIGN_START);
    gtk_widget_set_valign(label, GTK_ALIGN_CENTER);

    gtk_widget_set_hexpand(input, TRUE);

    gtk_box_append(GTK_BOX(row), label);
    gtk_box_append(GTK_BOX(row), input);

    return row;
}

GtkWidget *patient_ui_create(AppState *state)
{
    GtkWidget *page = gtk_box_new(GTK_ORIENTATION_VERTICAL, 20);

    gtk_widget_set_hexpand(page, TRUE);
    gtk_widget_set_halign(page, GTK_ALIGN_FILL);

    GtkWidget *heading = gtk_label_new("Register New Patient");
    gtk_widget_add_css_class(heading, "page-title");
    gtk_widget_set_halign(heading, GTK_ALIGN_START);

    GtkWidget *subtitle = gtk_label_new(
        "Enter patient details to add them to the hospital system.");

    gtk_widget_set_halign(subtitle, GTK_ALIGN_START);

    GtkWidget *form = gtk_box_new(GTK_ORIENTATION_VERTICAL, 16);

    gtk_widget_set_margin_top(form, 20);
    gtk_widget_set_hexpand(form, TRUE);
    gtk_widget_set_halign(form, GTK_ALIGN_FILL);

    int next_id = patient_generate_next_id(&state->hospital->patients);

    char id_text[32];

    if (next_id == -1)
        snprintf(id_text, sizeof(id_text), "Unavailable");
    else
        snprintf(id_text, sizeof(id_text), "%d", next_id);

    GtkWidget *id_entry = gtk_entry_new();
    gtk_editable_set_text(GTK_EDITABLE(id_entry), id_text);
    gtk_editable_set_editable(GTK_EDITABLE(id_entry), FALSE);

    GtkWidget *name_entry = gtk_entry_new();
    gtk_entry_set_placeholder_text(GTK_ENTRY(name_entry), "Enter patient name");

    GtkWidget *age_entry = gtk_entry_new();
    gtk_entry_set_placeholder_text(GTK_ENTRY(age_entry), "Enter age");

    GtkWidget *complaint_entry = gtk_entry_new();
    gtk_entry_set_placeholder_text(GTK_ENTRY(complaint_entry), "Describe the complaint");

    GtkWidget *severity_dropdown =
        gtk_drop_down_new_from_strings(
            (const char *[]){
                "1 - Low",
                "2 - Moderate",
                "3 - Serious",
                "4 - Severe",
                "5 - Critical",
                NULL
            });

    gtk_box_append(GTK_BOX(form), create_form_row("Patient ID", id_entry));
    gtk_box_append(GTK_BOX(form), create_form_row("Patient Name", name_entry));
    gtk_box_append(GTK_BOX(form), create_form_row("Age", age_entry));
    gtk_box_append(GTK_BOX(form), create_form_row("Complaint", complaint_entry));
    gtk_box_append(GTK_BOX(form), create_form_row("Severity", severity_dropdown));

    PatientForm *form_state = g_new0(PatientForm, 1);

    form_state->app_state = state;
    form_state->id_entry = id_entry;
    form_state->name_entry = name_entry;
    form_state->age_entry = age_entry;
    form_state->complaint_entry = complaint_entry;
    form_state->severity_dropdown = severity_dropdown;
    form_state->status_label = gtk_label_new("");

    gtk_widget_set_halign(form_state->status_label, GTK_ALIGN_START);

    GtkWidget *register_button = gtk_button_new_with_label("Register Patient");
    gtk_widget_add_css_class(register_button, "suggested-action");
    gtk_widget_set_halign(register_button, GTK_ALIGN_START);

    g_signal_connect(register_button, "clicked",
        G_CALLBACK(on_register_clicked), form_state);

    gtk_box_append(GTK_BOX(form), form_state->status_label);
    gtk_box_append(GTK_BOX(form), register_button);

    gtk_box_append(GTK_BOX(page), heading);
    gtk_box_append(GTK_BOX(page), subtitle);
    gtk_box_append(GTK_BOX(page), form);

    return page;
}

static void on_register_clicked(GtkButton *button, gpointer user_data)
{
    (void)button;

    PatientForm *form = user_data;
    Hospital *hospital = form->app_state->hospital;

    const char *name =
        gtk_editable_get_text(GTK_EDITABLE(form->name_entry));

    const char *age_text =
        gtk_editable_get_text(GTK_EDITABLE(form->age_entry));

    const char *complaint =
        gtk_editable_get_text(GTK_EDITABLE(form->complaint_entry));

    if (strlen(name) == 0 || strlen(age_text) == 0 ||
        strlen(complaint) == 0)
    {
        gtk_label_set_text(GTK_LABEL(form->status_label),
            "Please fill in all fields.");
        return;
    }

    char *endptr;
    long age = strtol(age_text, &endptr, 10);

    if (endptr == age_text || *endptr != '\0' || age < 0 || age > 120)
    {
        gtk_label_set_text(GTK_LABEL(form->status_label),
            "Enter a valid age (0-120).");
        return;
    }

    if (strlen(name) >= MAX_NAME_LENGTH ||
        strlen(complaint) >= MAX_COMPLAINT_LENGTH)
    {
        gtk_label_set_text(GTK_LABEL(form->status_label),
            "Name or complaint is too long.");
        return;
    }

    int next_id = patient_generate_next_id(&hospital->patients);

    if (next_id == -1)
    {
        gtk_label_set_text(GTK_LABEL(form->status_label),
            "Could not generate patient ID.");
        return;
    }

    Patient patient = {0};
    patient.id = next_id;

    snprintf(patient.name, sizeof(patient.name), "%s", name);
    patient.age = (int)age;
    snprintf(patient.complaint, sizeof(patient.complaint), "%s", complaint);

    patient.severity =
        (int)gtk_drop_down_get_selected(
            GTK_DROP_DOWN(form->severity_dropdown)) + 1;

    if (!hospital_register_patient(hospital, patient))
    {
        gtk_label_set_text(GTK_LABEL(form->status_label),
            "Registration failed. Please try again.");
        return;
    }

    if (!records_save_patients(
            form->app_state->patients_filepath,
            &hospital->patients))
    {
        priority_queue_remove_by_id(&hospital->emergency_queue, patient.id);
        patient_remove_by_id(&hospital->patients, patient.id);

        gtk_label_set_text(GTK_LABEL(form->status_label),
            "Registration failed: could not save patient records.");
        return;
    }

    char message[120];
    snprintf(message, sizeof(message),
        "Patient registered and saved! ID: %d", next_id);

    gtk_label_set_text(GTK_LABEL(form->status_label), message);

    gtk_editable_set_text(GTK_EDITABLE(form->name_entry), "");
    gtk_editable_set_text(GTK_EDITABLE(form->age_entry), "");
    gtk_editable_set_text(GTK_EDITABLE(form->complaint_entry), "");

    int updated_id = patient_generate_next_id(&hospital->patients);
    char id_text[32];
    if (updated_id == -1)
        snprintf(id_text, sizeof(id_text), "Unavailable");
    else
        snprintf(id_text, sizeof(id_text), "%d", updated_id);

    gtk_editable_set_text(GTK_EDITABLE(form->id_entry), id_text);
}
