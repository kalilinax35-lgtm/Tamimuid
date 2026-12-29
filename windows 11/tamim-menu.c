#include <gtk/gtk.h>

static void run_app(GtkButton *btn, gpointer cmd) {
    g_spawn_command_line_async((const gchar *)cmd, NULL);
    gtk_main_quit();
}

static void on_power_off(GtkButton *btn, gpointer user_data) {
    g_spawn_command_line_async("systemctl poweroff", NULL);
}

int main(int argc, char *argv[]) {
    gtk_init(&argc, &argv);

    GtkWidget *win = gtk_window_new(GTK_WINDOW_TOPLEVEL);
    gtk_window_set_title(GTK_WINDOW_TOPLEVEL, "TamimMenu");
    gtk_window_set_decorated(GTK_WINDOW(win), FALSE);
    gtk_window_set_resizable(GTK_WINDOW(win), FALSE);
    gtk_window_set_keep_above(GTK_WINDOW(win), TRUE);
    gtk_window_set_default_size(GTK_WINDOW(win), 340, 380);

    GdkDisplay *disp = gdk_display_get_default();
    GdkMonitor *mon = gdk_display_get_primary_monitor(disp);
    GdkRectangle geo;
    gdk_monitor_get_geometry(mon, &geo);

    int x = geo.x + (geo.width - 340) / 2;
    int y = geo.y + geo.height - 44 - 392;
    gtk_window_move(GTK_WINDOW(win), x, y);

    GtkCssProvider *css = gtk_css_provider_new();
    gtk_css_provider_load_from_data(css,
        "window { background-color: rgba(30, 36, 48, 0.98); border: 1px solid rgba(255,255,255,0.14); border-radius: 12px; }"
        "#title { color: #e2e8f0; font-size: 14px; font-weight: bold; }"
        "button { background: rgba(255,255,255,0.06); color: #f3f4f6; border: none; border-radius: 8px; padding: 12px; font-weight: bold; }"
        "button:hover { background: rgba(59,130,246,0.35); }"
        "#power-btn { background: rgba(239,68,68,0.2); color: #fca5a5; padding: 8px 14px; }",
        -1, NULL);
    gtk_style_context_add_provider_for_screen(
        gdk_screen_get_default(), GTK_STYLE_PROVIDER(css), GTK_STYLE_PROVIDER_PRIORITY_APPLICATION);

    GtkWidget *vbox = gtk_box_new(GTK_ORIENTATION_VERTICAL, 12);
    gtk_container_set_border_width(GTK_CONTAINER(vbox), 16);
    gtk_container_add(GTK_CONTAINER(win), vbox);

    GtkWidget *title = gtk_label_new("TamimUI Apps");
    gtk_widget_set_name(title, "title");
    gtk_widget_set_halign(title, GTK_ALIGN_START);
    gtk_box_pack_start(GTK_BOX(vbox), title, FALSE, FALSE, 0);

    GtkWidget *grid = gtk_grid_new();
    gtk_grid_set_row_spacing(GTK_GRID(grid), 10);
    gtk_grid_set_column_spacing(GTK_GRID(grid), 10);
    gtk_grid_set_column_homogeneous(GTK_GRID(grid), TRUE);
    gtk_box_pack_start(GTK_BOX(vbox), grid, TRUE, TRUE, 0);

    GtkWidget *b_files = gtk_button_new_with_label("📁 Files");
    g_signal_connect(b_files, "clicked", G_CALLBACK(run_app), "pcmanfm");
    gtk_grid_attach(GTK_GRID(grid), b_files, 0, 0, 1, 1);

    GtkWidget *b_term = gtk_button_new_with_label("⌨️ Terminal");
    g_signal_connect(b_term, "clicked", G_CALLBACK(run_app), "lxterminal");
    gtk_grid_attach(GTK_GRID(grid), b_term, 1, 0, 1, 1);

    GtkWidget *b_browser = gtk_button_new_with_label("🌐 Browser");
    g_signal_connect(b_browser, "clicked", G_CALLBACK(run_app), "falkon");
    gtk_grid_attach(GTK_GRID(grid), b_browser, 0, 1, 1, 1);

    GtkWidget *b_editor = gtk_button_new_with_label("📝 Editor");
    g_signal_connect(b_editor, "clicked", G_CALLBACK(run_app), "lite-xl");
    gtk_grid_attach(GTK_GRID(grid), b_editor, 1, 1, 1, 1);

    GtkWidget *footer = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 0);
    gtk_box_pack_end(GTK_BOX(vbox), footer, FALSE, FALSE, 0);

    GtkWidget *user_lbl = gtk_label_new("Tamim");
    gtk_box_pack_start(GTK_BOX(footer), user_lbl, FALSE, FALSE, 0);

    GtkWidget *btn_power = gtk_button_new_with_label("⏻ Power");
    gtk_widget_set_name(btn_power, "power-btn");
    g_signal_connect(btn_power, "clicked", G_CALLBACK(on_power_off), NULL);
    gtk_box_pack_end(GTK_BOX(footer), btn_power, FALSE, FALSE, 0);

    g_signal_connect(win, "destroy", G_CALLBACK(gtk_main_quit), NULL);

    gtk_widget_show_all(win);
    gtk_main();
    return 0;
}
