#include <gtk/gtk.h>

static void activate(GtkApplication *app, gpointer user_data)
{
    (void)user_data;  // Suppress unused parameter warning

    GtkWidget *window;
    GtkWidget *label;
    GtkWidget *box;

    window = gtk_application_window_new(app);

    gtk_window_set_title(GTK_WINDOW(window),
                         "Emergency Hospital Management System");

    gtk_window_set_default_size(GTK_WINDOW(window), 900, 600);

    box = gtk_box_new(GTK_ORIENTATION_VERTICAL, 20);

    gtk_widget_set_margin_top(box, 40);
    gtk_widget_set_margin_start(box, 40);
    gtk_widget_set_margin_end(box, 40);

    label = gtk_label_new("Emergency Hospital Management System");

    gtk_box_append(GTK_BOX(box), label);
    gtk_window_set_child(GTK_WINDOW(window), box);

    gtk_window_present(GTK_WINDOW(window));
}

int main(int argc, char **argv)
{
    GtkApplication *app;
    int status;

    app = gtk_application_new(
        "com.ehms.hospital",
        G_APPLICATION_DEFAULT_FLAGS
    );

    g_signal_connect(app, "activate", G_CALLBACK(activate), NULL);

    status = g_application_run(G_APPLICATION(app), argc, argv);

    g_object_unref(app);

    return status;
}