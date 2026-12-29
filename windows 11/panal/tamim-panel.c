cat <<'EOF' > ~/Documents/"windows 11"/panal/tamim-panel.c
#include <gtk/gtk.h>
#include <time.h>

static gboolean update_clock(gpointer label) {
    time_t now = time(NULL);
    struct tm *t = localtime(&now);
    char buf[64];
    strftime(buf, sizeof(buf), "%I:%M %p\n%d/%m/%Y", t);
    gtk_label_set_text(GTK_LABEL(label), buf);
    return TRUE;
}

static void on_spawn(GtkButton *btn, gpointer cmd) {
    g_spawn_command_line_async((const gchar *)cmd, NULL);
}

static GtkWidget *make_icon_btn(const char *icon_path, const char *fallback, const char *cmd, int size) {
    GtkWidget *btn = gtk_button_new();
    gtk_button_set_relief(GTK_BUTTON(btn), GTK_RELIEF_NONE);
    if (g_file_test(icon_path, G_FILE_TEST_EXISTS)) {
        GdkPixbuf *pb = gdk_pixbuf_new_from_file_at_scale(icon_path, size, size, TRUE, NULL);
        if (pb) {
            gtk_button_set_image(GTK_BUTTON(btn), gtk_image_new_from_pixbuf(pb));
            g_object_unref(pb);
        } else {
            gtk_button_set_label(GTK_BUTTON(btn), fallback);
        }
    } else {
        gtk_button_set_label(GTK_BUTTON(btn), fallback);
    }
    g_signal_connect(btn, "clicked", G_CALLBACK(on_spawn), (gpointer)cmd);
    return btn;
}

int main(int argc, char *argv[]) {
    gtk_init(&argc, &argv);

    GtkWidget *win = gtk_window_new(GTK_WINDOW_TOPLEVEL);
    gtk_window_set_title(GTK_WINDOW(win), "TamimPanel");
    gtk_window_set_type_hint(GTK_WINDOW(win), GDK_WINDOW_TYPE_HINT_DOCK);
    gtk_window_set_decorated(GTK_WINDOW(win), FALSE);
    gtk_window_set_resizable(GTK_WINDOW(win), FALSE);
    gtk_window_set_keep_above(GTK_WINDOW(win), TRUE);

    GdkScreen *screen = gtk_widget_get_screen(win);
    GdkVisual *visual = gdk_screen_get_rgba_visual(screen);
    if (visual) gtk_widget_set_visual(win, visual);

    GdkDisplay *disp = gdk_display_get_default();
    GdkMonitor *mon = gdk_display_get_monitor(disp, 0);
    GdkRectangle geo;
    if (mon) gdk_monitor_get_geometry(mon, &geo);
    else { geo.x = 0; geo.y = 0; geo.width = 1366; geo.height = 768; }

    int panel_h = 48;
    gtk_window_set_default_size(GTK_WINDOW(win), geo.width, panel_h);
    gtk_widget_set_size_request(win, geo.width, panel_h);
    gtk_window_move(GTK_WINDOW(win), geo.x, geo.y + geo.height - panel_h);

    GtkCssProvider *css = gtk_css_provider_new();
    gtk_css_provider_load_from_data(css,
        "window { background-color: rgba(28, 32, 42, 0.90); border-top: 1px solid rgba(255,255,255,0.10); }"
        "button { background: transparent; border: none; border-radius: 6px; padding: 6px 8px; margin: 4px 2px; color: #f3f4f6; }"
        "button:hover { background-color: rgba(255,255,255,0.10); }"
        "button:active { background-color: rgba(255,255,255,0.16); }"
        "#clock { color: #f1f5f9; font-size: 11px; font-weight: 500; padding: 0 14px; }"
        "#tray { color: #cbd5e1; font-size: 12px; padding-right: 6px; }",
        -1, NULL);
    gtk_style_context_add_provider_for_screen(
        screen, GTK_STYLE_PROVIDER(css), GTK_STYLE_PROVIDER_PRIORITY_APPLICATION);

    GtkWidget *root = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 0);
    gtk_container_add(GTK_CONTAINER(win), root);

    GtkWidget *center = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 4);
    gtk_widget_set_halign(center, GTK_ALIGN_CENTER);
    gtk_box_pack_start(GTK_BOX(root), center, TRUE, TRUE, 0);

    const char *home = g_get_home_dir();
    char p_start[512], p_search[512], p_files[512], p_term[512], p_browser[512], menu_cmd[512];
    snprintf(p_start,   sizeof(p_start),   "%s/Documents/windows 11/icons/start.svg", home);
    snprintf(p_search,  sizeof(p_search),  "%s/Documents/windows 11/icons/search.svg", home);
    snprintf(p_files,   sizeof(p_files),   "%s/Documents/windows 11/icons/folder.svg", home);
    snprintf(p_term,    sizeof(p_term),    "%s/Documents/windows 11/icons/terminal.svg", home);
    snprintf(p_browser, sizeof(p_browser), "%s/Documents/windows 11/icons/browser.svg", home);
    snprintf(menu_cmd,  sizeof(menu_cmd),  "\"%s/Documents/windows 11/menu/tamim-menu\"", home);

    gtk_box_pack_start(GTK_BOX(center), make_icon_btn(p_start,   "⊞",  menu_cmd,     24), FALSE, FALSE, 0);
    gtk_box_pack_start(GTK_BOX(center), make_icon_btn(p_search,  "🔍", menu_cmd,     22), FALSE, FALSE, 0);
    gtk_box_pack_start(GTK_BOX(center), make_icon_btn(p_files,   "📁", "pcmanfm",    24), FALSE, FALSE, 0);
    gtk_box_pack_start(GTK_BOX(center), make_icon_btn(p_term,    ">_", "lxterminal", 24), FALSE, FALSE, 0);
    gtk_box_pack_start(GTK_BOX(center), make_icon_btn(p_browser, "🌐", "falkon",     24), FALSE, FALSE, 0);

    GtkWidget *clock = gtk_label_new("00:00");
    gtk_widget_set_name(clock, "clock");
    gtk_label_set_justify(GTK_LABEL(clock), GTK_JUSTIFY_RIGHT);
    gtk_box_pack_end(GTK_BOX(root), clock, FALSE, FALSE, 0);

    update_clock(clock);
    g_timeout_add_seconds(1, update_clock, clock);

    gtk_widget_show_all(win);
    gtk_main();
    return 0;
}
EOF
