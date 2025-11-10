#include <gtk/gtk.h>
#include "process.h"

#define MAX_PROCESSES 1024

typedef struct {
    GtkWidget *treeview;
    GtkListStore *store;
} AppWidgets;

// Get the path of the top visible row
GtkTreePath* get_top_visible_path(GtkTreeView *treeview) {
    GtkTreePath *path;
    GtkTreeViewColumn *column;
    int row_y;

    gtk_tree_view_get_visible_range(treeview, &path, NULL);
    return path; // path must be freed later with gtk_tree_path_free
}

// Populate the GTK table while preserving top visible row
void populate_process_table(AppWidgets *widgets) {
    // Remember top visible row
    GtkTreePath *top_path = NULL;
    gtk_tree_view_get_visible_range(GTK_TREE_VIEW(widgets->treeview), &top_path, NULL);

    gtk_list_store_clear(widgets->store);

    ProcessInfo list[MAX_PROCESSES];
    int count = get_process_list(list, MAX_PROCESSES);

    for (int i = 0; i < count; i++) {
        GtkTreeIter iter;
        gtk_list_store_append(widgets->store, &iter);

        char cpu_str[16], mem_str[16];
        snprintf(cpu_str, sizeof(cpu_str), "%.1f", list[i].cpu);
        snprintf(mem_str, sizeof(mem_str), "%.1f", list[i].mem);

        gtk_list_store_set(widgets->store, &iter,
                           0, list[i].pid,
                           1, list[i].name,
                           2, cpu_str,
                           3, mem_str,
                           -1);
    }

    // Restore scroll to previous top row
    if (top_path) {
        gtk_tree_view_scroll_to_cell(GTK_TREE_VIEW(widgets->treeview),
                                     top_path, NULL, TRUE, 0.0, 0.0);
        gtk_tree_path_free(top_path);
    }
}

// Auto-refresh callback
gboolean auto_refresh_callback(gpointer data) {
    AppWidgets *widgets = (AppWidgets*)data;
    populate_process_table(widgets);
    return TRUE;
}

int main(int argc, char *argv[]) {
    gtk_init(&argc, &argv);

    GtkWidget *window = gtk_window_new(GTK_WINDOW_TOPLEVEL);
    gtk_window_set_title(GTK_WINDOW(window), "Process Task Manager");
    gtk_window_set_default_size(GTK_WINDOW(window), 700, 500);
    g_signal_connect(window, "destroy", G_CALLBACK(gtk_main_quit), NULL);

    GtkWidget *vbox = gtk_box_new(GTK_ORIENTATION_VERTICAL, 5);
    gtk_container_set_border_width(GTK_CONTAINER(vbox), 10);
    gtk_container_add(GTK_CONTAINER(window), vbox);

    GtkListStore *store = gtk_list_store_new(4,
                                             G_TYPE_INT,
                                             G_TYPE_STRING,
                                             G_TYPE_STRING,
                                             G_TYPE_STRING);

    GtkWidget *treeview = gtk_tree_view_new_with_model(GTK_TREE_MODEL(store));

    GtkCellRenderer *renderer;
    GtkTreeViewColumn *column;
    const char *titles[] = {"PID", "Process Name", "CPU%", "Memory"};

    for (int i = 0; i < 4; i++) {
        renderer = gtk_cell_renderer_text_new();
        column = gtk_tree_view_column_new_with_attributes(titles[i], renderer, "text", i, NULL);
        gtk_tree_view_column_set_resizable(column, TRUE);
        gtk_tree_view_append_column(GTK_TREE_VIEW(treeview), column);
    }

    GtkWidget *scrolled = gtk_scrolled_window_new(NULL, NULL);
    gtk_container_add(GTK_CONTAINER(scrolled), treeview);
    gtk_box_pack_start(GTK_BOX(vbox), scrolled, TRUE, TRUE, 0);

    AppWidgets widgets = {treeview, store};

    populate_process_table(&widgets);

    g_timeout_add_seconds(1, auto_refresh_callback, &widgets);

    gtk_widget_show_all(window);
    gtk_main();

    return 0;
}
