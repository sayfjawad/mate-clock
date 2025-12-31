#include <gtk/gtk.h>
#include <time.h>

static gboolean update_time(gpointer label) {
    time_t now = time(NULL);
    struct tm *tm = localtime(&now);

    char buf[64];
    strftime(buf, sizeof(buf), "%H:%M:%S", tm);

    gtk_label_set_text(GTK_LABEL(label), buf);
    return TRUE;
}

int main(int argc, char *argv[]) {
    gtk_init(&argc, &argv);

    GtkWidget *window = gtk_window_new(GTK_WINDOW_TOPLEVEL);
    gtk_window_set_title(GTK_WINDOW(window), "Clock");
    gtk_window_set_default_size(GTK_WINDOW(window), 200, 80);
    gtk_window_set_decorated(GTK_WINDOW(window), FALSE);
    gtk_window_set_keep_above(GTK_WINDOW(window), TRUE);
    gtk_window_set_resizable(GTK_WINDOW(window), FALSE);

    GtkWidget *label = gtk_label_new(NULL);

    PangoFontDescription *font = pango_font_description_from_string("Monospace 36");
    gtk_widget_override_font(label, font);
    pango_font_description_free(font);

    gtk_container_add(GTK_CONTAINER(window), label);

    g_timeout_add_seconds(1, update_time, label);
    update_time(label);

    g_signal_connect(window, "destroy", G_CALLBACK(gtk_main_quit), NULL);

    gtk_widget_show_all(window);
    gtk_main();

    return 0;
}