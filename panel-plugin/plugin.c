#ifdef HAVE_XFCE_REVISION_H
#include "xfce-revision.h"
#endif

#include <gtk/gtk.h>
#include <libxfce4panel/libxfce4panel.h>
#include <libxfce4ui/libxfce4ui.h>
#include <libxfce4util/libxfce4util.h>

#include "appearance.h"
#include "xfconf-backend.h"

typedef struct
{
  XfcePanelPlugin *plugin;
  GtkWidget *button;
  GtkWidget *image;
  GtkWidget *settings_dialog;
  GtkWidget *light_gtk_entry;
  GtkWidget *light_icon_entry;
  GtkWidget *light_wm_entry;
  GtkWidget *dark_gtk_entry;
  GtkWidget *dark_icon_entry;
  GtkWidget *dark_wm_entry;
  AppearanceConfig config;
  gboolean backend_ready;
} AppearancePlugin;

static void appearance_plugin_construct (XfcePanelPlugin *plugin);

XFCE_PANEL_PLUGIN_REGISTER (appearance_plugin_construct);

static void
appearance_plugin_save (XfcePanelPlugin  *plugin,
                        AppearancePlugin *appearance)
{
  XfceRc *rc;
  gchar *file;

  file = xfce_panel_plugin_save_location (plugin, TRUE);
  if (G_UNLIKELY (file == NULL))
    {
      g_warning ("Failed to open plugin config file");
      return;
    }

  rc = xfce_rc_simple_open (file, FALSE);
  g_free (file);

  if (G_UNLIKELY (rc == NULL))
    return;

  xfce_rc_write_entry (rc, "light-gtk-theme", appearance->config.light.gtk_theme);
  xfce_rc_write_entry (rc, "light-icon-theme", appearance->config.light.icon_theme);
  xfce_rc_write_entry (rc, "light-wm-theme", appearance->config.light.wm_theme);
  xfce_rc_write_entry (rc, "dark-gtk-theme", appearance->config.dark.gtk_theme);
  xfce_rc_write_entry (rc, "dark-icon-theme", appearance->config.dark.icon_theme);
  xfce_rc_write_entry (rc, "dark-wm-theme", appearance->config.dark.wm_theme);
  xfce_rc_close (rc);
}

static void
appearance_plugin_read (AppearancePlugin *appearance)
{
  XfceRc *rc;
  gchar *file;
  const gchar *value;

  appearance_config_init_defaults (&appearance->config);

  file = xfce_panel_plugin_save_location (appearance->plugin, TRUE);
  if (G_UNLIKELY (file == NULL))
    return;

  rc = xfce_rc_simple_open (file, TRUE);
  g_free (file);

  if (G_UNLIKELY (rc == NULL))
    return;

  value = xfce_rc_read_entry (rc, "light-gtk-theme", appearance->config.light.gtk_theme);
  g_free (appearance->config.light.gtk_theme);
  appearance->config.light.gtk_theme = g_strdup (value);

  value = xfce_rc_read_entry (rc, "light-icon-theme", appearance->config.light.icon_theme);
  g_free (appearance->config.light.icon_theme);
  appearance->config.light.icon_theme = g_strdup (value);

  value = xfce_rc_read_entry (rc, "light-wm-theme", appearance->config.light.wm_theme);
  g_free (appearance->config.light.wm_theme);
  appearance->config.light.wm_theme = g_strdup (value);

  value = xfce_rc_read_entry (rc, "dark-gtk-theme", appearance->config.dark.gtk_theme);
  g_free (appearance->config.dark.gtk_theme);
  appearance->config.dark.gtk_theme = g_strdup (value);

  value = xfce_rc_read_entry (rc, "dark-icon-theme", appearance->config.dark.icon_theme);
  g_free (appearance->config.dark.icon_theme);
  appearance->config.dark.icon_theme = g_strdup (value);

  value = xfce_rc_read_entry (rc, "dark-wm-theme", appearance->config.dark.wm_theme);
  g_free (appearance->config.dark.wm_theme);
  appearance->config.dark.wm_theme = g_strdup (value);

  xfce_rc_close (rc);
}

static void
appearance_plugin_set_icon (AppearancePlugin *appearance,
                            const gchar      *icon_name)
{
  xfce_panel_set_image_from_source (GTK_IMAGE (appearance->image),
                                    icon_name,
                                    gtk_icon_theme_get_default (),
                                    xfce_panel_plugin_get_icon_size (appearance->plugin),
                                    gtk_widget_get_scale_factor (appearance->image));
}

static void
appearance_plugin_refresh (AppearancePlugin *appearance)
{
  AppearanceMode mode;
  g_autofree gchar *tooltip = NULL;

  if (!appearance->backend_ready)
    {
      gtk_widget_set_tooltip_text (appearance->button, _("Appearance backend unavailable"));
      appearance_plugin_set_icon (appearance, "dialog-warning");
      return;
    }

  mode = appearance_detect_current (&appearance->config);
  tooltip = appearance_mode_to_tooltip (mode);

  gtk_widget_set_tooltip_text (appearance->button, tooltip);
  appearance_plugin_set_icon (appearance, appearance_mode_to_icon_name (mode));
}

static void
appearance_plugin_button_clicked (GtkButton        *button,
                                  AppearancePlugin *appearance)
{
  AppearanceMode current_mode;
  AppearanceMode next_mode;
  g_autoptr(GError) error = NULL;

  if (!appearance->backend_ready)
    {
      g_warning ("Appearance backend is unavailable");
      return;
    }

  current_mode = appearance_detect_current (&appearance->config);
  next_mode = appearance_next (current_mode);

  if (!appearance_apply (&appearance->config, next_mode, &error))
    {
      g_warning ("Unable to apply appearance mode: %s",
                 error != NULL ? error->message : "unknown error");
    }

  appearance_plugin_refresh (appearance);
}

static GtkWidget *
appearance_plugin_add_labeled_entry (GtkWidget   *grid,
                                     const gchar *label_text,
                                     gint         row,
                                     const gchar *value)
{
  GtkWidget *label;
  GtkWidget *entry;

  label = gtk_label_new (label_text);
  gtk_widget_set_halign (label, GTK_ALIGN_START);
  gtk_grid_attach (GTK_GRID (grid), label, 0, row, 1, 1);

  entry = gtk_entry_new ();
  gtk_entry_set_text (GTK_ENTRY (entry), value != NULL ? value : "");
  gtk_grid_attach (GTK_GRID (grid), entry, 1, row, 1, 1);

  return entry;
}

static void
appearance_plugin_update_config_from_dialog (AppearancePlugin *appearance)
{
  g_free (appearance->config.light.gtk_theme);
  appearance->config.light.gtk_theme = g_strdup (gtk_entry_get_text (GTK_ENTRY (appearance->light_gtk_entry)));

  g_free (appearance->config.light.icon_theme);
  appearance->config.light.icon_theme = g_strdup (gtk_entry_get_text (GTK_ENTRY (appearance->light_icon_entry)));

  g_free (appearance->config.light.wm_theme);
  appearance->config.light.wm_theme = g_strdup (gtk_entry_get_text (GTK_ENTRY (appearance->light_wm_entry)));

  g_free (appearance->config.dark.gtk_theme);
  appearance->config.dark.gtk_theme = g_strdup (gtk_entry_get_text (GTK_ENTRY (appearance->dark_gtk_entry)));

  g_free (appearance->config.dark.icon_theme);
  appearance->config.dark.icon_theme = g_strdup (gtk_entry_get_text (GTK_ENTRY (appearance->dark_icon_entry)));

  g_free (appearance->config.dark.wm_theme);
  appearance->config.dark.wm_theme = g_strdup (gtk_entry_get_text (GTK_ENTRY (appearance->dark_wm_entry)));
}

static void
appearance_plugin_configure_response (GtkDialog        *dialog,
                                      gint              response_id,
                                      AppearancePlugin *appearance)
{
  if (response_id == GTK_RESPONSE_OK)
    {
      appearance_plugin_update_config_from_dialog (appearance);
      appearance_plugin_save (appearance->plugin, appearance);
      appearance_plugin_refresh (appearance);
    }

  gtk_widget_destroy (GTK_WIDGET (dialog));
}

static void
appearance_plugin_configure (XfcePanelPlugin  *plugin,
                             AppearancePlugin *appearance)
{
  GtkWidget *dialog;
  GtkWidget *content_area;
  GtkWidget *grid;

  if (appearance->settings_dialog != NULL)
    {
      gtk_window_present (GTK_WINDOW (appearance->settings_dialog));
      return;
    }

  dialog = xfce_titled_dialog_new_with_mixed_buttons (_("Light/Dark Toggle"),
                                                      GTK_WINDOW (gtk_widget_get_toplevel (GTK_WIDGET (plugin))),
                                                      GTK_DIALOG_DESTROY_WITH_PARENT,
                                                      "window-close-symbolic", _("_Cancel"), GTK_RESPONSE_CANCEL,
                                                      "document-save-symbolic", _("_Save"), GTK_RESPONSE_OK,
                                                      NULL);
  appearance->settings_dialog = dialog;
  g_object_add_weak_pointer (G_OBJECT (dialog), (gpointer *) &appearance->settings_dialog);

  content_area = gtk_dialog_get_content_area (GTK_DIALOG (dialog));
  grid = gtk_grid_new ();
  gtk_grid_set_row_spacing (GTK_GRID (grid), 6);
  gtk_grid_set_column_spacing (GTK_GRID (grid), 12);
  gtk_container_set_border_width (GTK_CONTAINER (grid), 12);
  gtk_box_pack_start (GTK_BOX (content_area), grid, TRUE, TRUE, 0);

  appearance->light_gtk_entry = appearance_plugin_add_labeled_entry (grid, _("Light GTK theme"), 0, appearance->config.light.gtk_theme);
  appearance->light_icon_entry = appearance_plugin_add_labeled_entry (grid, _("Light icon theme"), 1, appearance->config.light.icon_theme);
  appearance->light_wm_entry = appearance_plugin_add_labeled_entry (grid, _("Light xfwm theme"), 2, appearance->config.light.wm_theme);
  appearance->dark_gtk_entry = appearance_plugin_add_labeled_entry (grid, _("Dark GTK theme"), 3, appearance->config.dark.gtk_theme);
  appearance->dark_icon_entry = appearance_plugin_add_labeled_entry (grid, _("Dark icon theme"), 4, appearance->config.dark.icon_theme);
  appearance->dark_wm_entry = appearance_plugin_add_labeled_entry (grid, _("Dark xfwm theme"), 5, appearance->config.dark.wm_theme);

  g_signal_connect (dialog, "response",
                    G_CALLBACK (appearance_plugin_configure_response), appearance);

  gtk_widget_show_all (dialog);
}

static AppearancePlugin *
appearance_plugin_new (XfcePanelPlugin *plugin)
{
  AppearancePlugin *appearance;
  g_autoptr(GError) error = NULL;

  appearance = g_slice_new0 (AppearancePlugin);
  appearance->plugin = plugin;
  appearance_plugin_read (appearance);

  appearance->button = gtk_button_new ();
  gtk_button_set_relief (GTK_BUTTON (appearance->button), GTK_RELIEF_NONE);
  gtk_widget_set_can_focus (appearance->button, FALSE);
  gtk_widget_show (appearance->button);

  appearance->image = gtk_image_new ();
  gtk_widget_show (appearance->image);
  gtk_container_add (GTK_CONTAINER (appearance->button), appearance->image);

  g_signal_connect (appearance->button, "clicked",
                    G_CALLBACK (appearance_plugin_button_clicked), appearance);

  appearance->backend_ready = appearance_xfconf_backend_init (&error);
  if (!appearance->backend_ready)
    {
      g_warning ("Unable to initialize xfconf backend: %s",
                 error != NULL ? error->message : "unknown error");
    }

  appearance_plugin_refresh (appearance);

  return appearance;
}

static void
appearance_plugin_free (XfcePanelPlugin  *plugin,
                        AppearancePlugin *appearance)
{
  if (appearance->backend_ready)
    appearance_xfconf_backend_shutdown ();

  if (appearance->settings_dialog != NULL)
    gtk_widget_destroy (appearance->settings_dialog);

  appearance_config_clear (&appearance->config);
  gtk_widget_destroy (appearance->button);
  g_slice_free (AppearancePlugin, appearance);
}

static gboolean
appearance_plugin_size_changed (XfcePanelPlugin  *plugin,
                                gint              size,
                                AppearancePlugin *appearance)
{
  GtkOrientation orientation;

  orientation = xfce_panel_plugin_get_orientation (plugin);
  if (orientation == GTK_ORIENTATION_HORIZONTAL)
    gtk_widget_set_size_request (GTK_WIDGET (plugin), -1, size);
  else
    gtk_widget_set_size_request (GTK_WIDGET (plugin), size, -1);

  appearance_plugin_refresh (appearance);
  return TRUE;
}

static void
appearance_plugin_about (XfcePanelPlugin *plugin)
{
  const gchar *authors[] =
    {
      "Pawel Bednarz",
      NULL
    };

  gtk_show_about_dialog (NULL,
                         "logo-icon-name", "preferences-desktop-theme",
                         "license", xfce_get_license_text (XFCE_LICENSE_TEXT_GPL),
                         "version", VERSION_FULL,
                         "program-name", _("Light/Dark Toggle"),
                         "comments", _("Toggle between light and dark Xfce appearance profiles."),
                         "authors", authors,
                         NULL);
}

static void
appearance_plugin_construct (XfcePanelPlugin *plugin)
{
  AppearancePlugin *appearance;

  xfce_textdomain (GETTEXT_PACKAGE, PACKAGE_LOCALE_DIR, "UTF-8");

  appearance = appearance_plugin_new (plugin);

  gtk_container_add (GTK_CONTAINER (plugin), appearance->button);
  xfce_panel_plugin_add_action_widget (plugin, appearance->button);

  g_signal_connect (plugin, "free-data",
                    G_CALLBACK (appearance_plugin_free), appearance);
  g_signal_connect (plugin, "save",
                    G_CALLBACK (appearance_plugin_save), appearance);
  g_signal_connect (plugin, "size-changed",
                    G_CALLBACK (appearance_plugin_size_changed), appearance);

  xfce_panel_plugin_menu_show_configure (plugin);
  g_signal_connect (plugin, "configure-plugin",
                    G_CALLBACK (appearance_plugin_configure), appearance);

  xfce_panel_plugin_menu_show_about (plugin);
  g_signal_connect (plugin, "about",
                    G_CALLBACK (appearance_plugin_about), NULL);
}
