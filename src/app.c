
#include <stdio.h>

#include "app.h"
#include "patient_ui.h"
#include "emergency_ui.h"
#include "doctor_ui.h"
#include "records.h"
#include "bed_ui.h"

/* Sidebar page indexes */
#define NAV_DASHBOARD 0
#define NAV_PATIENTS 1
#define NAV_EMERGENCY 2
#define NAV_DOCTORS 3
#define NAV_BEDS 4
#define NAV_REPORTS 5

/* Function declarations */
static void show_dashboard(AppState *state);
static void clear_content_area(GtkWidget *content);
static GtkWidget *create_sidebar(AppState *state);
static void set_active_nav(AppState *state, int index);
static void show_placeholder(
    AppState *state,
    const char *title,
    const char *description
);

static GtkWidget *create_metric_card(
    const char *title,
    const char *value
);

/* Navigation callbacks */
static void on_dashboard_clicked(GtkButton *button, gpointer user_data);
static void on_patients_clicked(GtkButton *button, gpointer user_data);
static void on_emergency_queue_clicked(GtkButton *button, gpointer user_data);
static void on_doctors_clicked(GtkButton *button, gpointer user_data);
static void on_beds_clicked(GtkButton *button, gpointer user_data);
static void on_reports_clicked(GtkButton *button, gpointer user_data);


/* Remove the currently displayed page */
static void clear_content_area(GtkWidget *content)
{
    GtkWidget *child;

    while ((child = gtk_widget_get_first_child(content)) != NULL)
    {
        gtk_box_remove(GTK_BOX(content), child);
    }
}


/* Update the active sidebar button */
static void set_active_nav(AppState *state, int index)
{
    for (int i = 0; i < 6; i++)
    {
        if (state->nav_buttons[i] == NULL)
            continue;

        if (i == index)
        {
            gtk_widget_add_css_class(
                state->nav_buttons[i],
                "active"
            );
        }
        else
        {
            gtk_widget_remove_css_class(
                state->nav_buttons[i],
                "active"
            );
        }
    }
}


/* Dashboard navigation */
static void on_dashboard_clicked(
    GtkButton *button,
    gpointer user_data)
{
    (void)button;

    AppState *state = user_data;

    set_active_nav(state, NAV_DASHBOARD);
    show_dashboard(state);
}


/* Patients navigation */
static void on_patients_clicked(
    GtkButton *button,
    gpointer user_data)
{
    (void)button;

    AppState *state = user_data;

    set_active_nav(state, NAV_PATIENTS);
    clear_content_area(state->content_area);

    GtkWidget *page = patient_ui_create(state);

    gtk_box_append(
        GTK_BOX(state->content_area),
        page
    );
}


/* Emergency queue navigation */
static void on_emergency_queue_clicked(
    GtkButton *button,
    gpointer user_data)
{
    (void)button;

    AppState *state = user_data;

    set_active_nav(state, NAV_EMERGENCY);
    clear_content_area(state->content_area);

    GtkWidget *page = emergency_ui_create(state);

    gtk_box_append(
        GTK_BOX(state->content_area),
        page
    );
}


/* Doctors navigation */
static void on_doctors_clicked(
    GtkButton *button,
    gpointer user_data)
{
    (void)button;

    AppState *state = user_data;

    set_active_nav(state, NAV_DOCTORS);
    clear_content_area(state->content_area);

    GtkWidget *page = doctor_ui_create(state);

    gtk_box_append(
        GTK_BOX(state->content_area),
        page
    );
}


/* Beds navigation */
static void on_beds_clicked(
    GtkButton *button,
    gpointer user_data)
{
    (void)button;

    AppState *state = user_data;

    set_active_nav(state, NAV_BEDS);
    clear_content_area(state->content_area);

    GtkWidget *page = bed_ui_create(state);

    gtk_box_append(
        GTK_BOX(state->content_area),
        page
    );
}


/* Reports navigation */
static void on_reports_clicked(
    GtkButton *button,
    gpointer user_data)
{
    (void)button;

    AppState *state = user_data;

    set_active_nav(state, NAV_REPORTS);

    show_placeholder(
        state,
        "Reports",
        "Hospital reports and statistics will be available here."
    );
}


/* Display placeholder pages */
static void show_placeholder(
    AppState *state,
    const char *title,
    const char *description)
{
    clear_content_area(state->content_area);

    GtkWidget *heading = gtk_label_new(title);

    gtk_widget_add_css_class(
        heading,
        "page-title"
    );

    gtk_widget_set_halign(
        heading,
        GTK_ALIGN_START
    );

    GtkWidget *subtitle = gtk_label_new(description);

    gtk_widget_set_halign(
        subtitle,
        GTK_ALIGN_START
    );

    gtk_box_append(
        GTK_BOX(state->content_area),
        heading
    );

    gtk_box_append(
        GTK_BOX(state->content_area),
        subtitle
    );
}


/* Create dashboard metric card */
static GtkWidget *create_metric_card(
    const char *title,
    const char *value)
{
    GtkWidget *card =
        gtk_box_new(GTK_ORIENTATION_VERTICAL, 8);

    gtk_widget_add_css_class(
        card,
        "metric-card"
    );

    gtk_widget_set_hexpand(card, TRUE);

    GtkWidget *heading = gtk_label_new(title);
    GtkWidget *number = gtk_label_new(value);

    gtk_widget_add_css_class(
        heading,
        "metric-heading"
    );

    gtk_widget_add_css_class(
        number,
        "metric-number"
    );

    gtk_widget_set_halign(heading, GTK_ALIGN_START);
    gtk_widget_set_halign(number, GTK_ALIGN_START);

    gtk_box_append(GTK_BOX(card), heading);
    gtk_box_append(GTK_BOX(card), number);

    return card;
}



/* Display dashboard */
static void show_dashboard(AppState *state)
{
    clear_content_area(state->content_area);

    GtkWidget *heading = gtk_label_new("Dashboard");
    gtk_widget_add_css_class(heading, "page-title");
    gtk_widget_set_halign(heading, GTK_ALIGN_START);

    GtkWidget *subtitle = gtk_label_new(
        "Hospital overview and emergency status");
    gtk_widget_set_halign(subtitle, GTK_ALIGN_START);

    /* Patient statistics */
    GtkWidget *metrics =
        gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 16);

    int total_patients = state->hospital->patients.size;
    int waiting_patients = state->hospital->emergency_queue.size;

    int treated_patients = 0;
    int critical_cases = 0;

    PatientNode *patient =
        state->hospital->patients.head;

    while (patient != NULL)
    {
        if (patient->data.status == PATIENT_TREATED)
            treated_patients++;

        if (patient->data.severity == 5 &&
            patient->data.status == PATIENT_WAITING)
            critical_cases++;

        patient = patient->next;
    }

    char patient_count[32];
    char waiting_count[32];
    char treated_count[32];
    char critical_count[32];

    snprintf(patient_count, sizeof(patient_count), "%d", total_patients);
    snprintf(waiting_count, sizeof(waiting_count), "%d", waiting_patients);
    snprintf(treated_count, sizeof(treated_count), "%d", treated_patients);
    snprintf(critical_count, sizeof(critical_count), "%d", critical_cases);

    gtk_box_append(GTK_BOX(metrics),
        create_metric_card("Total Patients", patient_count));

    gtk_box_append(GTK_BOX(metrics),
        create_metric_card("Waiting Patients", waiting_count));

    gtk_box_append(GTK_BOX(metrics),
        create_metric_card("Treated Patients", treated_count));

    gtk_box_append(GTK_BOX(metrics),
        create_metric_card("Critical Cases", critical_count));

    /* Doctor statistics */
    int total_doctors = 0;
    int available_doctors = 0;
    int unavailable_doctors = 0;

    DoctorNode *doctor =
        state->hospital->doctors.head;

    while (doctor != NULL)
    {
        total_doctors++;

        if (doctor->data.available)
            available_doctors++;
        else
            unavailable_doctors++;

        doctor = doctor->next;
    }

    char total_doctor_count[32];
    char available_doctor_count[32];
    char unavailable_doctor_count[32];

    snprintf(total_doctor_count, sizeof(total_doctor_count),
             "%d", total_doctors);

    snprintf(available_doctor_count, sizeof(available_doctor_count),
             "%d", available_doctors);

    snprintf(unavailable_doctor_count, sizeof(unavailable_doctor_count),
             "%d", unavailable_doctors);

    GtkWidget *doctor_heading =
        gtk_label_new("Doctor Overview");

    gtk_widget_add_css_class(doctor_heading, "section-title");
    gtk_widget_set_halign(doctor_heading, GTK_ALIGN_START);

    GtkWidget *doctor_metrics =
        gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 16);

    gtk_box_append(GTK_BOX(doctor_metrics),
        create_metric_card("Total Doctors", total_doctor_count));

    gtk_box_append(GTK_BOX(doctor_metrics),
        create_metric_card("Available Doctors", available_doctor_count));

    gtk_box_append(GTK_BOX(doctor_metrics),
        create_metric_card("Unavailable Doctors", unavailable_doctor_count));

    gtk_box_append(GTK_BOX(state->content_area), heading);
    gtk_box_append(GTK_BOX(state->content_area), subtitle);
    gtk_box_append(GTK_BOX(state->content_area), metrics);
    gtk_box_append(GTK_BOX(state->content_area), doctor_heading);
    gtk_box_append(GTK_BOX(state->content_area), doctor_metrics);


    /* Bed statistics */
    int total_beds = 0;
    int occupied_beds = 0;
    int available_beds = 0;

    BedNode *bed = state->hospital->beds.head;

    while (bed != NULL)
    {
        total_beds++;

        if (bed->data.occupied)
            occupied_beds++;
        else
            available_beds++;

        bed = bed->next;
    }

    char total_bed_count[32];
    char occupied_bed_count[32];
    char available_bed_count[32];

    snprintf(total_bed_count, sizeof(total_bed_count),
             "%d", total_beds);

    snprintf(occupied_bed_count, sizeof(occupied_bed_count),
             "%d", occupied_beds);

    snprintf(available_bed_count, sizeof(available_bed_count),
             "%d", available_beds);

    GtkWidget *bed_heading =
        gtk_label_new("Bed Overview");

    gtk_widget_add_css_class(bed_heading, "section-title");
    gtk_widget_set_halign(bed_heading, GTK_ALIGN_START);

    GtkWidget *bed_metrics =
        gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 16);

    gtk_box_append(GTK_BOX(bed_metrics),
        create_metric_card("Total Beds", total_bed_count));

    gtk_box_append(GTK_BOX(bed_metrics),
        create_metric_card("Beds in Use", occupied_bed_count));

    gtk_box_append(GTK_BOX(bed_metrics),
        create_metric_card("Available Beds", available_bed_count));

    gtk_box_append(GTK_BOX(state->content_area), bed_heading);
    gtk_box_append(GTK_BOX(state->content_area), bed_metrics);

}



/* Create sidebar */
static GtkWidget *create_sidebar(AppState *state)
{
    GtkWidget *sidebar =
        gtk_box_new(GTK_ORIENTATION_VERTICAL, 12);

    gtk_widget_set_size_request(sidebar, 220, -1);

    gtk_widget_set_margin_top(sidebar, 24);
    gtk_widget_set_margin_start(sidebar, 16);
    gtk_widget_set_margin_end(sidebar, 16);
    gtk_widget_set_margin_bottom(sidebar, 20);

    GtkWidget *title = gtk_label_new("EHMS");

    gtk_widget_add_css_class(
        title,
        "brand-title"
    );

    gtk_widget_set_halign(
        title,
        GTK_ALIGN_START
    );

    gtk_widget_set_margin_start(title, 12);

    gtk_box_append(
        GTK_BOX(sidebar),
        title
    );

    const char *items[] = {
        "Dashboard",
        "Patients",
        "Emergency Queue",
        "Doctors",
        "Beds",
        "Reports"
    };

    /* Create all six navigation buttons */
    for (int i = 0; i < 6; i++)
    {
        GtkWidget *button =
            gtk_button_new_with_label(items[i]);

        gtk_widget_add_css_class(
            button,
            "nav-button"
        );

        gtk_widget_set_hexpand(button, TRUE);

        state->nav_buttons[i] = button;

        switch (i)
        {
            case NAV_DASHBOARD:
                g_signal_connect(
                    button,
                    "clicked",
                    G_CALLBACK(on_dashboard_clicked),
                    state
                );
                break;

            case NAV_PATIENTS:
                g_signal_connect(
                    button,
                    "clicked",
                    G_CALLBACK(on_patients_clicked),
                    state
                );
                break;

            case NAV_EMERGENCY:
                g_signal_connect(
                    button,
                    "clicked",
                    G_CALLBACK(on_emergency_queue_clicked),
                    state
                );
                break;

            case NAV_DOCTORS:
                g_signal_connect(
                    button,
                    "clicked",
                    G_CALLBACK(on_doctors_clicked),
                    state
                );
                break;

            case NAV_BEDS:
                g_signal_connect(
                    button,
                    "clicked",
                    G_CALLBACK(on_beds_clicked),
                    state
                );
                break;

            case NAV_REPORTS:
                g_signal_connect(
                    button,
                    "clicked",
                    G_CALLBACK(on_reports_clicked),
                    state
                );
                break;
        }

        gtk_box_append(
            GTK_BOX(sidebar),
            button
        );
    }

    /* Dashboard is selected initially */
    set_active_nav(state, NAV_DASHBOARD);

    return sidebar;
}


/* Load application styles */
static void load_styles(void)
{
    const char *css =
        "window { background: #F3F6FA; }"

        ".sidebar { background: #FFFFFF; }"

        ".brand-title {"
        "  font-size: 26px;"
        "  font-weight: bold;"
        "  color: #245A9B;"
        "  margin-bottom: 24px;"
        "}"

        ".nav-button {"
        "  background: transparent;"
        "  color: #475569;"
        "  border-radius: 8px;"
        "  padding: 12px;"
        "  border: none;"
        "}"

        ".nav-button:hover {"
        "  background: #EAF1FC;"
        "}"

        ".nav-button.active {"
        "  background: #EAF1FC;"
        "  color: #245A9B;"
        "  font-weight: bold;"
        "  border-left: 4px solid #245A9B;"
        "}"

        ".page-title {"
        "  font-size: 26px;"
        "  font-weight: bold;"
        "  color: #172B4D;"
        "}"

        ".metric-card {"
        "  background: #FFFFFF;"
        "  border: 1px solid #E2E8F0;"
        "  border-radius: 12px;"
        "  padding: 20px;"
        "}"

        ".metric-heading {"
        "  color: #64748B;"
        "  font-size: 14px;"
        "}"

        ".metric-number {"
        "  color: #172B4D;"
        "  font-size: 30px;"
        "  font-weight: bold;"
        "}"

        ".queue-patient-details {"
        "  color: #172B4D;"
        "  font-size: 15px;"
        "}"

        ".queue-count {"
        "  color: #245A9B;"
        "  font-size: 16px;"
        "  font-weight: bold;"
        "}"

        ".queue-card {"
        "  background: #FFFFFF;"
        "  border: 1px solid #E2E8F0;"
        "  border-radius: 12px;"
        "  padding: 18px;"
        "}"

        ".severity-badge {"
        "  font-size: 14px;"
        "  font-weight: bold;"
        "}"

        ".severity-critical {"
        "  color: #DC2626;"
        "}"

        ".severity-high {"
        "  color: #EA580C;"
        "}"

        ".severity-moderate {"
        "  color: #CA8A04;"
        "}"

        ".severity-low {"
"  color: #16A34A;"
"}"

".doctor-name {"
"  color: #172B4D;"
"  font-size: 16px;"
"  font-weight: bold;"
"}"

".doctor-specialization {"
"  color: #64748B;"
"  font-size: 14px;"
"}"

".doctor-status {"
"  color: #172B4D;"
"  font-size: 13px;"
"  font-weight: bold;"
"}";

    GtkCssProvider *provider =
        gtk_css_provider_new();

    gtk_css_provider_load_from_string(
        provider,
        css
    );

    gtk_style_context_add_provider_for_display(
        gdk_display_get_default(),
        GTK_STYLE_PROVIDER(provider),
        GTK_STYLE_PROVIDER_PRIORITY_APPLICATION
    );

    g_object_unref(provider);
}


/* Application entry screen */

void app_activate(
    GtkApplication *app,
    gpointer user_data)
{
    AppState *state = user_data;

    if (state == NULL || state->hospital == NULL)
        return;

    /* Set the default doctor storage path if not provided */
    if (state->doctors_filepath == NULL)
        state->doctors_filepath = "data/doctors.txt";

    /* Load saved doctors */
    if (!records_load_doctors(
            state->doctors_filepath,
            state->hospital))
    {
        g_warning("Could not load doctor records from %s",
                  state->doctors_filepath);
    }

    if (state->beds_filepath == NULL)
    state->beds_filepath = "data/beds.txt";

    if (!records_load_beds(state->beds_filepath, state->hospital))
        g_warning("Could not load bed records from %s",
                state->beds_filepath);

    load_styles();

    state->window =
        gtk_application_window_new(app);

    gtk_window_set_title(
        GTK_WINDOW(state->window),
        "Emergency Hospital Management System"
    );

    gtk_window_set_default_size(
        GTK_WINDOW(state->window),
        1100,
        700
    );

    GtkWidget *main_box =
        gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 0);

    GtkWidget *sidebar =
        create_sidebar(state);

    gtk_widget_add_css_class(
        sidebar,
        "sidebar"
    );

    GtkWidget *content =
        gtk_box_new(GTK_ORIENTATION_VERTICAL, 24);

    state->content_area = content;

    gtk_widget_set_hexpand(content, TRUE);

    gtk_widget_set_margin_top(content, 32);
    gtk_widget_set_margin_start(content, 32);
    gtk_widget_set_margin_end(content, 32);
    gtk_widget_set_margin_bottom(content, 32);

    /* Show dashboard initially */
    show_dashboard(state);

    gtk_box_append(
        GTK_BOX(main_box),
        sidebar
    );

    gtk_box_append(
        GTK_BOX(main_box),
        content
    );

    gtk_window_set_child(
        GTK_WINDOW(state->window),
        main_box
    );

    gtk_window_present(
        GTK_WINDOW(state->window)
    );
}

