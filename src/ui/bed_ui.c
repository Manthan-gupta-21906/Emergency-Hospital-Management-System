
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>

#include "bed_ui.h"
#include "bed.h"
#include "hospital.h"
#include "records.h"

typedef struct
{
    AppState *app_state;
    GtkWidget *ward_entry;
    GtkWidget *patient_id_entry;
    GtkWidget *bed_id_entry;
    GtkWidget *status_label;
    GtkWidget *bed_list_box;
} BedForm;

static void refresh_bed_list(BedForm *form);

static void on_release_bed_clicked(GtkButton *button, gpointer user_data);
static void on_remove_bed_clicked(GtkButton *button, gpointer user_data);

static void set_status(BedForm *form, const char *message)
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

static int parse_positive_id(const char *text, int *id)
{
    if (is_blank(text))
        return 0;

    char *end = NULL;
    long value = strtol(text, &end, 10);

    if (*end != '\0' || value <= 0 || value > 2147483647L)
        return 0;

    *id = (int)value;
    return 1;
}

static int save_beds(BedForm *form)
{
    return records_save_beds(
        form->app_state->beds_filepath,
        &form->app_state->hospital->beds
    );
}


static void refresh_bed_list(BedForm *form)
{
    GtkWidget *child;

    while ((child = gtk_widget_get_first_child(form->bed_list_box)) != NULL)
        gtk_box_remove(GTK_BOX(form->bed_list_box), child);

    BedNode *current = form->app_state->hospital->beds.head;

    if (current == NULL)
    {
        GtkWidget *label = gtk_label_new("No beds registered yet.");
        gtk_widget_set_halign(label, GTK_ALIGN_START);
        gtk_box_append(GTK_BOX(form->bed_list_box), label);
        return;
    }

    while (current != NULL)
    {
        Bed *bed = &current->data;
        char details[512];

        if (bed->occupied)
        {
            Patient *patient = patient_find_by_id(
                &form->app_state->hospital->patients,
                bed->patient_id
            );

            if (patient != NULL)
            {
                snprintf(
                    details,
                    sizeof(details),
                    "Bed %d | Ward: %s | Occupied | Patient: %s (ID: %d)",
                    bed->id,
                    bed->ward,
                    patient->name,
                    bed->patient_id
                );
            }
            else
            {
                snprintf(
                    details,
                    sizeof(details),
                    "Bed %d | Ward: %s | Occupied | Patient ID: %d (not found)",
                    bed->id,
                    bed->ward,
                    bed->patient_id
                );
            }
        }
        else
        {
            snprintf(
                details,
                sizeof(details),
                "Bed %d | Ward: %s | Available",
                bed->id,
                bed->ward
            );
        }

        GtkWidget *row =
            gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 10);

        GtkWidget *label = gtk_label_new(NULL);
        char *escaped_details = g_markup_escape_text(details, -1);
        char *markup = g_strdup_printf(
            "<span foreground='#1b2b45'>%s</span>",
            escaped_details
        );

        gtk_label_set_markup(GTK_LABEL(label), markup);

        g_free(escaped_details);
        g_free(markup);

        gtk_widget_set_halign(label, GTK_ALIGN_START);
        gtk_widget_set_hexpand(label, TRUE);

        g_object_set_data(G_OBJECT(row), "bed-form", form);

        if (bed->occupied)
        {
            GtkWidget *release_button =
                gtk_button_new_with_label("Release");

            g_signal_connect(
                release_button,
                "clicked",
                G_CALLBACK(on_release_bed_clicked),
                GINT_TO_POINTER(bed->id)
            );

            gtk_box_append(GTK_BOX(row), release_button);
        }

        GtkWidget *remove_button =
            gtk_button_new_with_label("Remove");

        gtk_widget_add_css_class(remove_button, "destructive-action");

        g_signal_connect(
            remove_button,
            "clicked",
            G_CALLBACK(on_remove_bed_clicked),
            GINT_TO_POINTER(bed->id)
        );

        gtk_box_append(GTK_BOX(row), label);
        gtk_box_append(GTK_BOX(row), remove_button);
        gtk_box_append(GTK_BOX(form->bed_list_box), row);

        current = current->next;
    }
}



static void on_release_bed_clicked(
    GtkButton *button,
    gpointer user_data)
{
    (void)button;

    int id = GPOINTER_TO_INT(user_data);
    GtkWidget *row = gtk_widget_get_parent(GTK_WIDGET(button));

    BedForm *form =
        g_object_get_data(G_OBJECT(row), "bed-form");

    if (form == NULL)
        return;

    Bed *bed = bed_find_by_id(
        &form->app_state->hospital->beds, id);

    if (bed == NULL || !bed->occupied)
    {
        set_status(form, "Occupied bed not found.");
        return;
    }

    int old_patient_id = bed->patient_id;

    if (!hospital_release_bed(form->app_state->hospital, id))
    {
        set_status(form, "Bed release failed.");
        return;
    }

    if (!save_beds(form))
    {
        bed->occupied = 1;
        bed->patient_id = old_patient_id;
        set_status(form, "Saving failed. Bed release cancelled.");
    }
    else
    {
        set_status(form, "Bed released successfully.");
    }

    refresh_bed_list(form);
}

static void on_remove_bed_clicked(
    GtkButton *button,
    gpointer user_data)
{
    int id = GPOINTER_TO_INT(user_data);
    GtkWidget *row = gtk_widget_get_parent(GTK_WIDGET(button));

    BedForm *form =
        g_object_get_data(G_OBJECT(row), "bed-form");

    if (form == NULL)
        return;

    Bed *found = bed_find_by_id(
        &form->app_state->hospital->beds, id);

    if (found == NULL)
    {
        set_status(form, "Bed not found.");
        return;
    }

    Bed removed_bed = *found;

    if (!hospital_remove_bed(form->app_state->hospital, id))
    {
        set_status(form, "Cannot remove an occupied bed.");
        return;
    }

    if (!save_beds(form))
    {
        bed_register(
            &form->app_state->hospital->beds,
            removed_bed);

        set_status(form, "Saving failed. Bed removal cancelled.");
    }
    else
    {
        set_status(form, "Bed removed successfully.");
    }

    refresh_bed_list(form);
}


static void on_register_bed_clicked(
    GtkButton *button,
    gpointer user_data)
{
    (void)button;

    BedForm *form = user_data;

    const char *ward =
        gtk_editable_get_text(GTK_EDITABLE(form->ward_entry));

    if (is_blank(ward))
    {
        set_status(form, "Please enter a ward name.");
        return;
    }

    if (strlen(ward) >= MAX_WARD_LENGTH ||
        strpbrk(ward, "|\t\r\n") != NULL)
    {
        set_status(form, "Invalid ward name or input too long.");
        return;
    }

    Bed bed = {0};

    bed.id = bed_generate_next_id(
        &form->app_state->hospital->beds);

    if (bed.id <= 0)
    {
        set_status(form, "Unable to generate bed ID.");
        return;
    }

    snprintf(bed.ward, sizeof(bed.ward), "%s", ward);
    bed.occupied = 0;
    bed.patient_id = 0;

    if (!hospital_register_bed(form->app_state->hospital, bed))
    {
        set_status(form, "Bed registration failed.");
        return;
    }

    if (!save_beds(form))
    {
        hospital_remove_bed(form->app_state->hospital, bed.id);
        set_status(form, "Saving failed. Registration cancelled.");
        refresh_bed_list(form);
        return;
    }

    set_status(form, "Bed registered successfully.");
    gtk_editable_set_text(GTK_EDITABLE(form->ward_entry), "");
    refresh_bed_list(form);
}


static void on_assign_bed_clicked(
    GtkButton *button,
    gpointer user_data)
{
    (void)button;

    BedForm *form = user_data;

    int bed_id;
    int patient_id;

    const char *bed_text =
        gtk_editable_get_text(GTK_EDITABLE(form->bed_id_entry));

    const char *patient_text =
        gtk_editable_get_text(GTK_EDITABLE(form->patient_id_entry));

    if (!parse_positive_id(bed_text, &bed_id) ||
        !parse_positive_id(patient_text, &patient_id))
    {
        set_status(form, "Enter valid positive bed and patient IDs.");
        return;
    }

    if (!hospital_assign_bed(
            form->app_state->hospital,
            bed_id,
            patient_id))
    {
        set_status(
            form,
            "Assignment failed. Check bed availability and patient status.");
        return;
    }

    if (!save_beds(form))
    {
        hospital_release_bed(form->app_state->hospital, bed_id);
        set_status(form, "Saving failed. Assignment cancelled.");
        refresh_bed_list(form);
        return;
    }

    set_status(form, "Patient assigned to bed successfully.");

    gtk_editable_set_text(GTK_EDITABLE(form->bed_id_entry), "");
    gtk_editable_set_text(GTK_EDITABLE(form->patient_id_entry), "");

    refresh_bed_list(form);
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

GtkWidget *bed_ui_create(AppState *state)
{
    GtkWidget *page =
        gtk_box_new(GTK_ORIENTATION_VERTICAL, 12);

    gtk_widget_set_hexpand(page, TRUE);

    GtkWidget *heading = gtk_label_new("Bed Management");
    gtk_widget_add_css_class(heading, "page-title");
    gtk_widget_set_halign(heading, GTK_ALIGN_START);

    GtkWidget *subtitle = gtk_label_new(
        "Register beds, assign waiting patients, and manage occupancy."
    );
    gtk_widget_set_halign(subtitle, GTK_ALIGN_START);

    BedForm *form = g_new0(BedForm, 1);
    form->app_state = state;

    g_object_set_data_full(
        G_OBJECT(page), "bed-form", form, g_free);

    GtkWidget *form_box =
        gtk_box_new(GTK_ORIENTATION_VERTICAL, 14);

    form->ward_entry = gtk_entry_new();
    gtk_entry_set_placeholder_text(
        GTK_ENTRY(form->ward_entry), "Enter ward name");

    form->bed_id_entry = gtk_entry_new();
    gtk_entry_set_placeholder_text(
        GTK_ENTRY(form->bed_id_entry), "Enter bed ID");

    form->patient_id_entry = gtk_entry_new();
    gtk_entry_set_placeholder_text(
        GTK_ENTRY(form->patient_id_entry), "Enter patient ID");

    form->status_label = gtk_label_new("");
    gtk_widget_set_halign(form->status_label, GTK_ALIGN_START);
    gtk_label_set_wrap(GTK_LABEL(form->status_label), TRUE);

    form->bed_list_box =
        gtk_box_new(GTK_ORIENTATION_VERTICAL, 12);

    gtk_box_append(
        GTK_BOX(form_box),
        create_form_row("Ward Name", form->ward_entry));

    GtkWidget *register_button =
        gtk_button_new_with_label("Register Bed");

    gtk_widget_set_halign(register_button, GTK_ALIGN_START);
    gtk_widget_add_css_class(register_button, "suggested-action");

    g_signal_connect(
        register_button,
        "clicked",
        G_CALLBACK(on_register_bed_clicked),
        form
    );

    gtk_box_append(GTK_BOX(form_box), register_button);

    GtkWidget *assignment_heading =
        gtk_label_new("Assign Patient to Bed");
        gtk_box_append(GTK_BOX(form_box), assignment_heading);

    gtk_widget_add_css_class(assignment_heading, "section-title");
    gtk_widget_set_halign(assignment_heading, GTK_ALIGN_START);

    gtk_box_append(
        GTK_BOX(form_box),
        create_form_row("Bed ID", form->bed_id_entry));

    gtk_box_append(
        GTK_BOX(form_box),
        create_form_row("Patient ID", form->patient_id_entry));

    GtkWidget *assign_button =
        gtk_button_new_with_label("Assign Patient");

    gtk_widget_set_halign(assign_button, GTK_ALIGN_START);
    gtk_widget_add_css_class(assign_button, "suggested-action");

    g_signal_connect(
        assign_button,
        "clicked",
        G_CALLBACK(on_assign_bed_clicked),
        form
    );

    gtk_box_append(GTK_BOX(form_box), assign_button);

    GtkWidget *list_heading = gtk_label_new("Registered Beds");
    gtk_widget_add_css_class(list_heading, "section-title");
    gtk_widget_set_halign(list_heading, GTK_ALIGN_START);

    gtk_box_append(GTK_BOX(page), heading);
gtk_box_append(GTK_BOX(page), subtitle);
gtk_box_append(GTK_BOX(page), form_box);
gtk_box_append(GTK_BOX(page), form->status_label);
gtk_box_append(GTK_BOX(page), list_heading);
gtk_box_append(GTK_BOX(page), form->bed_list_box);
    refresh_bed_list(form);

    return page;
}
