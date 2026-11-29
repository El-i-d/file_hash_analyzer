#include <gtk/gtk.h>
#include <openssl/evp.h>
#include <stdio.h>

GtkWidget *result;

void calculate_hash(const char *path, const EVP_MD *algo,
                    const char *name, GString *output)
{
    FILE *file = fopen(path, "rb");

    if (file == NULL)
    {
        g_string_append(output, "Erreur d'ouverture\n");
        return;
    }

    EVP_MD_CTX *ctx = EVP_MD_CTX_new();
    unsigned char buffer[4096];
    unsigned char hash[EVP_MAX_MD_SIZE];
    unsigned int length;
    size_t bytes;

    if (ctx == NULL)
    {
        fclose(file);
        return;
    }

    int ok = EVP_DigestInit_ex(ctx, algo, NULL);

    while (ok && (bytes = fread(buffer, 1, sizeof(buffer), file)) > 0)
        ok = EVP_DigestUpdate(ctx, buffer, bytes);

    if (ok && !ferror(file) &&
        EVP_DigestFinal_ex(ctx, hash, &length) == 1)
    {
        g_string_append_printf(output, "%s :\n", name);

        for (unsigned int i = 0; i < length; i++)
            g_string_append_printf(output, "%02x", hash[i]);

        g_string_append(output, "\n\n");
    }
    else
        g_string_append(output, "Erreur de calcul\n");

    EVP_MD_CTX_free(ctx);
    fclose(file);
}

void open_file(GtkWidget *button, gpointer data)
{
    (void)button;

    GtkWidget *dialog = gtk_file_chooser_dialog_new(
        "Choisir un fichier",
        GTK_WINDOW(data),
        GTK_FILE_CHOOSER_ACTION_OPEN,
        "Annuler", GTK_RESPONSE_CANCEL,
        "Ouvrir", GTK_RESPONSE_ACCEPT,
        NULL);

    if (gtk_dialog_run(GTK_DIALOG(dialog)) == GTK_RESPONSE_ACCEPT)
    {
        char *path = gtk_file_chooser_get_filename(
            GTK_FILE_CHOOSER(dialog));

        GString *output = g_string_new("");

        calculate_hash(path, EVP_md5(), "MD5", output);
        calculate_hash(path, EVP_sha1(), "SHA-1", output);
        calculate_hash(path, EVP_sha256(), "SHA-256", output);

        gtk_label_set_text(GTK_LABEL(result), output->str);

        g_string_free(output, TRUE);
        g_free(path);
    }

    gtk_widget_destroy(dialog);
}

int main(int argc, char *argv[])
{
    gtk_init(&argc, &argv);

    GtkWidget *window = gtk_window_new(GTK_WINDOW_TOPLEVEL);
    gtk_window_set_title(GTK_WINDOW(window), "Calculateur de hash");
    gtk_window_set_default_size(GTK_WINDOW(window), 650, 300);

    GtkWidget *box = gtk_box_new(GTK_ORIENTATION_VERTICAL, 15);
    gtk_container_set_border_width(GTK_CONTAINER(box), 20);
    gtk_container_add(GTK_CONTAINER(window), box);

    GtkWidget *button = gtk_button_new_with_label("Ouvrir un fichier");
    result = gtk_label_new("Selectionnez un fichier a analyser.");

    gtk_label_set_selectable(GTK_LABEL(result), TRUE);
    gtk_label_set_line_wrap(GTK_LABEL(result), TRUE);

    gtk_box_pack_start(GTK_BOX(box), button, FALSE, FALSE, 0);
    gtk_box_pack_start(GTK_BOX(box), result, TRUE, TRUE, 0);

    g_signal_connect(button, "clicked", G_CALLBACK(open_file), window);
    g_signal_connect(window, "destroy", G_CALLBACK(gtk_main_quit), NULL);

    gtk_widget_show_all(window);
    gtk_main();

    return 0;
}
