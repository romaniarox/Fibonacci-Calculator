#include <gtk/gtk.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include "gui_bridge.h"

typedef struct {
    GtkWidget *entry;
    GtkWidget *text_view;
    GtkWidget *progress_bar;
    GtkWidget *window;
    GtkCssProvider *css_provider;
    int is_dark;
} Widgets;

const char *dark_css = "window, box, label, entry, textview, text { background-color: #2e3440; color: #eceff4; font-family: monospace; }";
const char *light_css = "window, box, label, entry, textview, text { background-color: #ffffff; color: #000000; font-family: monospace; }";

// Helper function to add two large numbers stored as strings
char* add_big_numbers(const char* num1, const char* num2) {
    int len1 = strlen(num1);
    int len2 = strlen(num2);
    int max_len = (len1 > len2 ? len1 : len2);
    char* result = malloc(max_len + 2);
    
    int i = len1 - 1, j = len2 - 1, k = 0, carry = 0;
    while (i >= 0 || j >= 0 || carry) {
        int sum = carry + (i >= 0 ? num1[i--] - '0' : 0) + (j >= 0 ? num2[j--] - '0' : 0);
        result[k++] = (sum % 10) + '0';
        carry = sum / 10;
    }
    result[k] = '\0';
    
    // Reverse the result string
    for (int low = 0, high = k - 1; low < high; low++, high--) {
        char temp = result[low];
        result[low] = result[high];
        result[high] = temp;
    }
    return result;
}

static void on_clear_clicked(GtkWidget *widget, gpointer data) {
    Widgets *w = (Widgets *)data;
    gtk_entry_set_text(GTK_ENTRY(w->entry), "");
    gtk_text_buffer_set_text(gtk_text_view_get_buffer(GTK_TEXT_VIEW(w->text_view)), "", -1);
    gtk_progress_bar_set_fraction(GTK_PROGRESS_BAR(w->progress_bar), 0.0);
    gtk_progress_bar_set_text(GTK_PROGRESS_BAR(w->progress_bar), "0%");
}

static void on_toggle_mode(GtkWidget *widget, gpointer data) {
    Widgets *w = (Widgets *)data;
    w->is_dark = !w->is_dark;
    gtk_css_provider_load_from_data(w->css_provider, w->is_dark ? dark_css : light_css, -1, NULL);
}

static void on_generate_clicked(GtkWidget *widget, gpointer data) {
    Widgets *w = (Widgets *)data;
    int n = atoi(gtk_entry_get_text(GTK_ENTRY(w->entry)));
    if (n <= 0) return;

    GtkTextBuffer *buffer = gtk_text_view_get_buffer(GTK_TEXT_VIEW(w->text_view));
    gtk_text_buffer_set_text(buffer, "Calculating... please wait for high terms.", -1);
    
    // Initial terms as strings
    char *a = strdup("1");
    char *b = strdup("1");
    
    // GtkTextIter for inserting text efficiently without freezing
    GtkTextIter iter;
    gtk_text_buffer_set_text(buffer, "", -1);
    gtk_text_buffer_get_start_iter(buffer, &iter);

    for (int i = 0; i < n; i++) {
        // Insert current term into the text view
        gtk_text_buffer_insert(buffer, &iter, a, -1);
        if (i < n - 1) gtk_text_buffer_insert(buffer, &iter, ", ", -1);

        // Calculate next term
        char *next = add_big_numbers(a, b);
        free(a);
        a = b;
        b = next;

        // Progress and UI Heartbeat
        if (i % 50 == 0 || i == n - 1) {
            double percent = (double)(i + 1) / n;
            gtk_progress_bar_set_fraction(GTK_PROGRESS_BAR(w->progress_bar), percent);
            char label[32];
            sprintf(label, "Progress: %.1f%%", percent * 100);
            gtk_progress_bar_set_text(GTK_PROGRESS_BAR(w->progress_bar), label);
            gtk_progress_bar_set_show_text(GTK_PROGRESS_BAR(w->progress_bar), TRUE);
            while (gtk_events_pending()) gtk_main_iteration();
        }
    }
    free(a);
    free(b);
}

void run_fib_gui(void) {
    gtk_init(NULL, NULL);
    Widgets *w = g_malloc(sizeof(Widgets));
    w->is_dark = 0;
    w->window = gtk_window_new(GTK_WINDOW_TOPLEVEL);
    gtk_window_set_title(GTK_WINDOW(w->window), "Fibonacci Generator (BigInt)");
    gtk_window_set_default_size(GTK_WINDOW(w->window), 700, 550);
    g_signal_connect(w->window, "destroy", G_CALLBACK(gtk_main_quit), NULL);

    w->css_provider = gtk_css_provider_new();
    gtk_style_context_add_provider_for_screen(gdk_screen_get_default(), 
        GTK_STYLE_PROVIDER(w->css_provider), GTK_STYLE_PROVIDER_PRIORITY_USER);

    GtkWidget *main_vbox = gtk_box_new(GTK_ORIENTATION_VERTICAL, 10);
    gtk_container_set_border_width(GTK_CONTAINER(main_vbox), 15);
    gtk_container_add(GTK_CONTAINER(w->window), main_vbox);

    GtkWidget *input_hbox = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 10);
    gtk_box_pack_start(GTK_BOX(input_hbox), gtk_label_new("Number of Terms:"), FALSE, FALSE, 0);
    w->entry = gtk_entry_new();
    gtk_box_pack_start(GTK_BOX(input_hbox), w->entry, TRUE, TRUE, 0);
    gtk_box_pack_start(GTK_BOX(main_vbox), input_hbox, FALSE, FALSE, 0);

    GtkWidget *btn_hbox = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 10);
    GtkWidget *gen_btn = gtk_button_new_with_label("Generate");
    GtkWidget *clr_btn = gtk_button_new_with_label("Clear");
    GtkWidget *tgl_btn = gtk_button_new_with_label("Toggle Dark/Light");
    gtk_box_pack_start(GTK_BOX(btn_hbox), gen_btn, TRUE, TRUE, 0);
    gtk_box_pack_start(GTK_BOX(btn_hbox), clr_btn, TRUE, TRUE, 0);
    gtk_box_pack_start(GTK_BOX(btn_hbox), tgl_btn, TRUE, TRUE, 0);
    gtk_box_pack_start(GTK_BOX(main_vbox), btn_hbox, FALSE, FALSE, 0);

    GtkWidget *scrolled = gtk_scrolled_window_new(NULL, NULL);
    w->text_view = gtk_text_view_new();
    gtk_text_view_set_editable(GTK_TEXT_VIEW(w->text_view), FALSE);
    gtk_text_view_set_wrap_mode(GTK_TEXT_VIEW(w->text_view), GTK_WRAP_WORD);
    gtk_container_add(GTK_CONTAINER(scrolled), w->text_view);
    gtk_box_pack_start(GTK_BOX(main_vbox), scrolled, TRUE, TRUE, 0);

    w->progress_bar = gtk_progress_bar_new();
    gtk_box_pack_start(GTK_BOX(main_vbox), w->progress_bar, FALSE, FALSE, 0);

    g_signal_connect(gen_btn, "clicked", G_CALLBACK(on_generate_clicked), w);
    g_signal_connect(clr_btn, "clicked", G_CALLBACK(on_clear_clicked), w);
    g_signal_connect(tgl_btn, "clicked", G_CALLBACK(on_toggle_mode), w);

    gtk_widget_show_all(w->window);
    gtk_main();
    g_free(w);
}