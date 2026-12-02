
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#include "doctor_ui.h"
#include "doctor.h"
#include "hospital.h"
#include "records.h"

typedef struct
{
    AppState *app_state;
    GtkWidget *name_entry;
    GtkWidget *specialization_entry;
    GtkWidget *status_label;
    GtkWidget *doctor_list_box;
} DoctorForm;

static void refresh_doctor_list(DoctorForm *form);

static void set_status(DoctorForm *form, const char *message)
{
    gtk_label_set_text(GTK_LABEL(form->status_label), message);
}

static int is_blank(const char *text)
{
    if (text == NULL || text[0] == '\0')
        return 1;

    while (*text != '\0')
    {
        if (!isspace((unsigned char)*text))
            return 0;
        text++;
    }

    return 1;
}

static int save_doctors(DoctorForm *form)
{
    return records_save_doctors(
        form->app_state->doctors_filepath,
        &form->app_state->hospital->doctors
    );
}

static void on_toggle_availability(
    GtkButton *button,
    gpointer user_data)
{
    (void)button;

    int id = GPOINTER_TO_INT(user_data);
    GtkWidget *row = gtk_widget_get_parent(GTK_WIDGET(button));

    DoctorForm *form =
        g_object_get_data(G_OBJECT(row), "doctor-form");

    if (form == NULL)
        return;

    Doctor *doctor = hospital_find_doctor(
        form->app_state->hospital, id);

    if (doctor == NULL)
    {
        set_status(form, "Doctor not found.");
        return;
    }

    int old_status = doctor->available;
    doctor->available = !old_status;

    if (!save_doctors(form))
    {
        doctor->available = old_status;
        set_status(form, "Could not save availability. Change cancelled.");
    }
    else
    {
        set_status(
            form,
            doctor->available
                ? "Doctor is now available."
                : "Doctor is now unavailable."
        );
    }

    refresh_doctor_list(form);
}

static void on_remove_doctor_clicked(
    GtkButton *button,
    gpointer user_data)
{
    (void)button;

    int id = GPOINTER_TO_INT(user_data);
    GtkWidget *row = gtk_widget_get_parent(GTK_WIDGET(button));

    DoctorForm *form =
        g_object_get_data(G_OBJECT(row), "doctor-form");

    if (form == NULL)
        return;

    Doctor *found = hospital_find_doctor(form->app_state->hospital, id);

    if (found == NULL)
    {
        set_status(form, "Doctor not found.");
        return;
    }

    Doctor removed_doctor = *found;

    if (!hospital_remove_doctor(form->app_state->hospital, id))
    {
        set_status(form, "Doctor removal failed.");
        return;
    }

    if (!save_doctors(form))
    {
        /* Restore the doctor if persistence fails. */
        hospital_register_doctor(
            form->app_state->hospital, removed_doctor);

        set_status(form, "Saving failed. Doctor removal cancelled.");
    }
    else
    {
        set_status(form, "Doctor removed successfully.");
    }

    refresh_doctor_list(form);
}

static void refresh_doctor_list(DoctorForm *form)
{
    GtkWidget *child;

    while ((child = gtk_widget_get_first_child(form->doctor_list_box)) != NULL)
        gtk_box_remove(GTK_BOX(form->doctor_list_box), child);

    DoctorNode *current = form->app_state->hospital->doctors.head;

    if (current == NULL)
    {
        GtkWidget *empty_label =
            gtk_label_new("No doctors registered yet.");

        gtk_widget_set_halign(empty_label, GTK_ALIGN_START);
        gtk_box_append(GTK_BOX(form->doctor_list_box), empty_label);
        return;
    }

    while (current != NULL)
    {
        Doctor *doctor = &current->data;

        GtkWidget *row =
            gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 12);

        GtkWidget *details_box =
            gtk_box_new(GTK_ORIENTATION_VERTICAL, 4);

        char name_text[160];
        char specialization_text[160];

        snprintf(name_text, sizeof(name_text), "Dr. %s", doctor->name);
        snprintf(
            specialization_text,
            sizeof(specialization_text),
            "%s  |  ID: %d",
            doctor->specialization,
            doctor->id
        );

        GtkWidget *name_label = gtk_label_new(name_text);
        GtkWidget *specialization_label =
            gtk_label_new(specialization_text);

        gtk_widget_set_halign(name_label, GTK_ALIGN_START);
gtk_widget_set_halign(specialization_label, GTK_ALIGN_START);

gtk_label_set_xalign(GTK_LABEL(name_label), 0.0);
gtk_label_set_xalign(GTK_LABEL(specialization_label), 0.0);

gtk_widget_add_css_class(name_label, "doctor-name");
gtk_widget_add_css_class(
    specialization_label,
    "doctor-specialization"
);


        gtk_box_append(GTK_BOX(details_box), name_label);
        gtk_box_append(GTK_BOX(details_box), specialization_label);

        GtkWidget *availability_button =
            gtk_button_new_with_label(
                doctor->available ? "Set Unavailable" : "Set Available"
            );

        GtkWidget *remove_button =
            gtk_button_new_with_label("Remove");

        gtk_widget_add_css_class(
            availability_button,
            doctor->available ? "warning" : "suggested-action"
        );
        gtk_widget_add_css_class(remove_button, "destructive-action");

        GtkWidget *status_label = gtk_label_new(
            doctor->available ? "Available" : "Unavailable"
        );
        gtk_widget_add_css_class(status_label, "doctor-status");
        gtk_widget_add_css_class(
            status_label,
            doctor->available ? "success" : "error"
        );

        gtk_widget_set_halign(status_label, GTK_ALIGN_CENTER);

        gtk_widget_set_hexpand(details_box, TRUE);

        g_object_set_data(
            G_OBJECT(row), "doctor-form", form);

        g_signal_connect(
            availability_button,
            "clicked",
            G_CALLBACK(on_toggle_availability),
            GINT_TO_POINTER(doctor->id)
        );

        g_signal_connect(
            remove_button,
            "clicked",
            G_CALLBACK(on_remove_doctor_clicked),
            GINT_TO_POINTER(doctor->id)
        );

        gtk_box_append(GTK_BOX(row), details_box);
        gtk_box_append(GTK_BOX(row), status_label);
        gtk_box_append(GTK_BOX(row), availability_button);
        gtk_box_append(GTK_BOX(row), remove_button);

        gtk_box_append(GTK_BOX(form->doctor_list_box), row);

        current = current->next;
    }
}

static void on_register_doctor_clicked(
    GtkButton *button,
    gpointer user_data)
{
    (void)button;

    DoctorForm *form = user_data;

    const char *name =
        gtk_editable_get_text(GTK_EDITABLE(form->name_entry));

    const char *specialization =
        gtk_editable_get_text(GTK_EDITABLE(form->specialization_entry));

    if (is_blank(name) || is_blank(specialization))
    {
        set_status(form, "Please fill in all fields.");
        return;
    }

    if (strlen(name) >= MAX_DOCTOR_NAME_LENGTH ||
        strlen(specialization) >= MAX_SPECIALIZATION_LENGTH)
    {
        set_status(form, "Input is too long.");
        return;
    }

    if (strpbrk(name, "|\t\r\n") != NULL ||
        strpbrk(specialization, "|\t\r\n") != NULL)
    {
        set_status(form, "Input cannot contain | or tab characters.");
        return;
    }

    Doctor doctor = {0};

    doctor.id = doctor_generate_next_id(
        &form->app_state->hospital->doctors);

    if (doctor.id <= 0)
    {
        set_status(form, "Unable to generate doctor ID.");
        return;
    }

    snprintf(doctor.name, sizeof(doctor.name), "%s", name);
    snprintf(
        doctor.specialization,
        sizeof(doctor.specialization),
        "%s",
        specialization
    );

    doctor.available = 1;

    if (!hospital_register_doctor(form->app_state->hospital, doctor))
    {
        set_status(form, "Doctor registration failed.");
        return;
    }

    if (!save_doctors(form))
    {
        hospital_remove_doctor(form->app_state->hospital, doctor.id);
        set_status(form, "Saving failed. Registration cancelled.");
        refresh_doctor_list(form);
        return;
    }

    set_status(form, "Doctor registered successfully.");

    gtk_editable_set_text(GTK_EDITABLE(form->name_entry), "");
    gtk_editable_set_text(GTK_EDITABLE(form->specialization_entry), "");

    refresh_doctor_list(form);
}

static GtkWidget *create_form_row(
    const char *label_text,
    GtkWidget *input)
{
    GtkWidget *row =
        gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 12);

    GtkWidget *label = gtk_label_new(label_text);

    gtk_widget_set_size_request(label, 130, -1);
    gtk_widget_set_halign(label, GTK_ALIGN_START);
    gtk_widget_set_hexpand(input, TRUE);

    gtk_box_append(GTK_BOX(row), label);
    gtk_box_append(GTK_BOX(row), input);

    return row;
}

GtkWidget *doctor_ui_create(AppState *state)
{
    GtkWidget *page =
        gtk_box_new(GTK_ORIENTATION_VERTICAL, 20);

    gtk_widget_set_hexpand(page, TRUE);

    GtkWidget *heading = gtk_label_new("Doctor Management");
    gtk_widget_add_css_class(heading, "page-title");
    gtk_widget_set_halign(heading, GTK_ALIGN_START);

    GtkWidget *subtitle = gtk_label_new(
        "Register doctors and manage hospital medical staff."
    );
    gtk_widget_set_halign(subtitle, GTK_ALIGN_START);

    DoctorForm *form = g_new0(DoctorForm, 1);
    form->app_state = state;

    g_object_set_data_full(
        G_OBJECT(page), "doctor-form", form, g_free);

    GtkWidget *form_box =
        gtk_box_new(GTK_ORIENTATION_VERTICAL, 14);

    form->name_entry = gtk_entry_new();
    gtk_entry_set_placeholder_text(
        GTK_ENTRY(form->name_entry), "Enter doctor name");

    form->specialization_entry = gtk_entry_new();
    gtk_entry_set_placeholder_text(
        GTK_ENTRY(form->specialization_entry), "Enter specialization");

    form->status_label = gtk_label_new("");
    gtk_widget_set_halign(form->status_label, GTK_ALIGN_START);

    form->doctor_list_box =
        gtk_box_new(GTK_ORIENTATION_VERTICAL, 12);

    gtk_box_append(
        GTK_BOX(form_box),
        create_form_row("Doctor Name", form->name_entry));

    gtk_box_append(
        GTK_BOX(form_box),
        create_form_row("Specialization", form->specialization_entry));

    GtkWidget *register_button =
        gtk_button_new_with_label("Register Doctor");

    gtk_widget_add_css_class(register_button, "suggested-action");
    gtk_widget_set_halign(register_button, GTK_ALIGN_START);

    g_signal_connect(
        register_button,
        "clicked",
        G_CALLBACK(on_register_doctor_clicked),
        form
    );

    gtk_box_append(GTK_BOX(form_box), form->status_label);
    gtk_box_append(GTK_BOX(form_box), register_button);

    GtkWidget *list_heading = gtk_label_new("Registered Doctors");
    gtk_widget_add_css_class(list_heading, "section-title");
    gtk_widget_set_halign(list_heading, GTK_ALIGN_START);

    gtk_box_append(GTK_BOX(page), heading);
    gtk_box_append(GTK_BOX(page), subtitle);
    gtk_box_append(GTK_BOX(page), form_box);
    gtk_box_append(GTK_BOX(page), list_heading);
    gtk_box_append(GTK_BOX(page), form->doctor_list_box);

    refresh_doctor_list(form);

    return page;
}
