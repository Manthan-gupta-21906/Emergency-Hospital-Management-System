
#ifndef APP_H
#define APP_H

#include <gtk/gtk.h>
#include "hospital.h"

typedef struct
{
    Hospital *hospital;

    GtkWidget *window;
    GtkWidget *content_area;

    /* Stores all five sidebar navigation buttons */
    GtkWidget *nav_buttons[5];

    const char *patients_filepath;
    const char *history_filepath;
    const char *doctors_filepath;
    const char *beds_filepath;

} AppState;

void app_activate(GtkApplication *app, gpointer user_data);

#endif
