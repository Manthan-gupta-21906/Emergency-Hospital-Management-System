
#include <stdlib.h>
#include <string.h>
#include <stdio.h>

#include "emergency_ui.h"
#include "queue.h"
#include "patient.h"

typedef struct
{
    AppState *state;
    GtkWidget *page;
} TreatmentContext;

/* Free callback data when the signal handler is destroyed. */
static void treatment_context_free(
    gpointer data,
    GClosure *closure
)
{
    (void)closure;
    g_free(data);
}

/* Display a GTK4 treatment status window. */
static void show_treatment_message(
    AppState *state,
    GtkMessageType type,
    const char *message,
    const char *details
)
{
    GtkWidget *dialog = gtk_window_new();

    gtk_window_set_title(
        GTK_WINDOW(dialog),
        "Treatment Status"
    );

    gtk_window_set_transient_for(
        GTK_WINDOW(dialog),
        GTK_WINDOW(state->window)
    );

    gtk_window_set_modal(GTK_WINDOW(dialog), TRUE);
    gtk_window_set_default_size(GTK_WINDOW(dialog), 380, -1);

    GtkWidget *box =
        gtk_box_new(GTK_ORIENTATION_VERTICAL, 12);

    gtk_widget_set_margin_top(box, 20);
    gtk_widget_set_margin_bottom(box, 20);
    gtk_widget_set_margin_start(box, 20);
    gtk_widget_set_margin_end(box, 20);

    const char *heading =
        type == GTK_MESSAGE_ERROR
            ? "Treatment Failed"
            : type == GTK_MESSAGE_INFO
                ? "Treatment Successful"
                : "Notice";

    GtkWidget *title = gtk_label_new(heading);
    gtk_widget_add_css_class(title, "page-title");

    GtkWidget *message_label = gtk_label_new(message);
    gtk_label_set_wrap(GTK_LABEL(message_label), TRUE);
    gtk_widget_set_halign(message_label, GTK_ALIGN_START);

    gtk_box_append(GTK_BOX(box), title);
    gtk_box_append(GTK_BOX(box), message_label);

    if (details != NULL)
    {
        GtkWidget *details_label = gtk_label_new(details);

        gtk_label_set_wrap(GTK_LABEL(details_label), TRUE);
        gtk_widget_set_halign(details_label, GTK_ALIGN_START);

        gtk_box_append(GTK_BOX(box), details_label);
    }

    GtkWidget *close_button =
        gtk_button_new_with_label("Close");

    gtk_widget_set_halign(close_button, GTK_ALIGN_END);

    g_signal_connect_swapped(
        close_button,
        "clicked",
        G_CALLBACK(gtk_window_destroy),
        dialog
    );

    gtk_box_append(GTK_BOX(box), close_button);

    gtk_window_set_child(GTK_WINDOW(dialog), box);
    gtk_window_present(GTK_WINDOW(dialog));
}

/* Handle the Treat Next Patient button. */
static void on_treat_next_clicked(
    GtkButton *button,
    gpointer user_data
)
{
    (void)button;

    TreatmentContext *context = user_data;
    AppState *state = context->state;

    Patient treated_patient;

    /* Treat the highest-priority waiting patient. */
    if (!hospital_treat_next(
            state->hospital,
            &treated_patient,
            state->patients_filepath,
            state->history_filepath))
    {
        show_treatment_message(
            state,
            GTK_MESSAGE_ERROR,
            "Unable to treat the next patient.",
            "The queue may be empty, or saving the treatment failed."
        );

        return;
    }

    /* Show treatment confirmation. */
    char *details = g_strdup_printf(
        "Patient: %s\n"
        "Patient ID: %d\n"
        "Age: %d\n"
        "Complaint: %s\n"
        "Severity: %d/5",
        treated_patient.name,
        treated_patient.id,
        treated_patient.age,
        treated_patient.complaint,
        treated_patient.severity
    );

    show_treatment_message(
        state,
        GTK_MESSAGE_INFO,
        "The patient has been marked as treated and the records have been saved.",
        details
    );

    g_free(details);

    /* Rebuild the emergency queue page. */
    GtkWidget *new_page = emergency_ui_create(state);

    gtk_box_remove(
        GTK_BOX(state->content_area),
        context->page
    );

    gtk_box_append(
        GTK_BOX(state->content_area),
        new_page
    );
}

/* Create the Emergency Queue page. */
GtkWidget *emergency_ui_create(AppState *state)
{
    GtkWidget *page =
        gtk_box_new(GTK_ORIENTATION_VERTICAL, 20);

    GtkWidget *heading = gtk_label_new("Emergency Queue");

    gtk_widget_add_css_class(heading, "page-title");
    gtk_widget_set_halign(heading, GTK_ALIGN_START);

    GtkWidget *subtitle =
        gtk_label_new("Patients ordered by emergency priority");

    gtk_widget_set_halign(subtitle, GTK_ALIGN_START);

    gtk_box_append(GTK_BOX(page), heading);
    gtk_box_append(GTK_BOX(page), subtitle);

    PriorityQueue *original =
        &state->hospital->emergency_queue;

    /* Display the number of waiting patients. */
    char count_text[64];

    snprintf(
        count_text,
        sizeof(count_text),
        "Patients waiting: %d",
        original->size
    );

    GtkWidget *count_label = gtk_label_new(count_text);

    gtk_widget_set_halign(count_label, GTK_ALIGN_START);
    gtk_widget_add_css_class(count_label, "queue-count");

    gtk_box_append(GTK_BOX(page), count_label);

    /* Create the treatment button. */
    GtkWidget *treat_button =
        gtk_button_new_with_label("Treat Next Patient");

    gtk_widget_set_halign(treat_button, GTK_ALIGN_START);

    gtk_widget_set_sensitive(
        treat_button,
        original->size > 0
    );

    TreatmentContext *context =
        g_new0(TreatmentContext, 1);

    context->state = state;
    context->page = page;

    g_signal_connect_data(
        treat_button,
        "clicked",
        G_CALLBACK(on_treat_next_clicked),
        context,
        treatment_context_free,
        0
    );

    gtk_box_append(GTK_BOX(page), treat_button);

    /* Display an empty-queue message if necessary. */
    if (original->size == 0)
    {
        GtkWidget *empty =
            gtk_label_new("No patients are currently waiting.");

        gtk_widget_set_halign(empty, GTK_ALIGN_START);

        gtk_box_append(GTK_BOX(page), empty);

        return page;
    }

    /* Copy the original heap so displaying it does not
       change the actual emergency queue. */
    PriorityQueue temp = {0};

    temp.size = original->size;
    temp.capacity = original->size;

    temp.patients =
        malloc((size_t)temp.size * sizeof(Patient));

    if (temp.patients == NULL)
    {
        GtkWidget *error =
            gtk_label_new(
                "Unable to allocate memory for queue display."
            );

        gtk_box_append(GTK_BOX(page), error);

        return page;
    }

    memcpy(
        temp.patients,
        original->patients,
        (size_t)temp.size * sizeof(Patient)
    );

    /* Display patients in priority order. */
    while (!priority_queue_is_empty(&temp))
    {
        Patient patient;

        if (!priority_queue_dequeue(&temp, &patient))
            break;

        char *details = g_strdup_printf(
            "Patient ID: %d\n"
            "Name: %s\n"
            "Age: %d\n"
            "Complaint: %s",
            patient.id,
            patient.name,
            patient.age,
            patient.complaint
        );

        GtkWidget *card =
            gtk_box_new(GTK_ORIENTATION_VERTICAL, 10);

        gtk_widget_add_css_class(card, "queue-card");

        /* Determine severity indicator. */
        const char *severity_text;
        const char *severity_class;

        switch (patient.severity)
        {
            case 5:
                severity_text = "CRITICAL - Severity 5/5";
                severity_class = "severity-critical";
                break;

            case 4:
                severity_text = "HIGH - Severity 4/5";
                severity_class = "severity-high";
                break;

            case 3:
                severity_text = "MODERATE - Severity 3/5";
                severity_class = "severity-moderate";
                break;

            default:
                severity_text = "LOW - Severity 1-2/5";
                severity_class = "severity-low";
                break;
        }

        GtkWidget *severity_label =
            gtk_label_new(severity_text);

        gtk_widget_add_css_class(
            severity_label,
            "severity-badge"
        );

        gtk_widget_add_css_class(
            severity_label,
            severity_class
        );

        gtk_widget_set_halign(
            severity_label,
            GTK_ALIGN_START
        );

        /* Patient information. */
        GtkWidget *label = gtk_label_new(details);

        gtk_widget_add_css_class(
            label,
            "queue-patient-details"
        );

        gtk_label_set_xalign(GTK_LABEL(label), 0.0f);
        gtk_label_set_wrap(GTK_LABEL(label), TRUE);

        gtk_widget_set_halign(
            label,
            GTK_ALIGN_START
        );

        gtk_box_append(GTK_BOX(card), severity_label);
        gtk_box_append(GTK_BOX(card), label);

        gtk_box_append(GTK_BOX(page), card);

        g_free(details);
    }

    free(temp.patients);

    return page;
}
