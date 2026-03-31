#include <glib/gi18n.h>

#include "appearance.h"
#include "xfconf-backend.h"

#define LIGHT_GTK_THEME "Adwaita"
#define DARK_GTK_THEME "Adwaita-dark"
#define LIGHT_ICON_THEME "Adwaita"
#define DARK_ICON_THEME "Adwaita"
#define LIGHT_WM_THEME "Default"
#define DARK_WM_THEME "Default"

static void
appearance_profile_clear (AppearanceProfile *profile)
{
  g_clear_pointer (&profile->gtk_theme, g_free);
  g_clear_pointer (&profile->icon_theme, g_free);
  g_clear_pointer (&profile->wm_theme, g_free);
}

static const AppearanceProfile *
appearance_config_get_profile (const AppearanceConfig *config,
                               AppearanceMode          mode)
{
  return mode == APPEARANCE_MODE_DARK ? &config->dark : &config->light;
}

void
appearance_config_init_defaults (AppearanceConfig *config)
{
  config->light.gtk_theme = g_strdup (LIGHT_GTK_THEME);
  config->light.icon_theme = g_strdup (LIGHT_ICON_THEME);
  config->light.wm_theme = g_strdup (LIGHT_WM_THEME);

  config->dark.gtk_theme = g_strdup (DARK_GTK_THEME);
  config->dark.icon_theme = g_strdup (DARK_ICON_THEME);
  config->dark.wm_theme = g_strdup (DARK_WM_THEME);
}

void
appearance_config_clear (AppearanceConfig *config)
{
  appearance_profile_clear (&config->light);
  appearance_profile_clear (&config->dark);
}

AppearanceMode
appearance_detect_current (const AppearanceConfig *config)
{
  g_autofree gchar *gtk_theme = NULL;

  gtk_theme = xfce_get_gtk_theme ();
  if (g_strcmp0 (gtk_theme, config->dark.gtk_theme) == 0)
    return APPEARANCE_MODE_DARK;

  return APPEARANCE_MODE_LIGHT;
}

AppearanceMode
appearance_next (AppearanceMode current)
{
  return current == APPEARANCE_MODE_DARK
         ? APPEARANCE_MODE_LIGHT
         : APPEARANCE_MODE_DARK;
}

gboolean
appearance_apply (const AppearanceConfig *config,
                  AppearanceMode         mode,
                  GError                **error)
{
  const AppearanceProfile *profile;

  profile = appearance_config_get_profile (config, mode);
  if (profile->gtk_theme == NULL || *profile->gtk_theme == '\0')
    {
      g_set_error_literal (error,
                           g_quark_from_static_string ("appearance-config-error"),
                           1,
                           "GTK theme is required for each appearance mode");
      return FALSE;
    }

  if (!xfce_set_gtk_theme (profile->gtk_theme, error))
    return FALSE;

  if (profile->icon_theme != NULL
      && *profile->icon_theme != '\0'
      && !xfce_set_icon_theme (profile->icon_theme, error))
    return FALSE;

  if (profile->wm_theme != NULL
      && *profile->wm_theme != '\0'
      && !xfce_set_wm_theme (profile->wm_theme, error))
    return FALSE;

  return TRUE;
}

gchar *
appearance_mode_to_tooltip (AppearanceMode mode)
{
  return g_strdup (mode == APPEARANCE_MODE_DARK
                   ? _("Appearance: Dark")
                   : _("Appearance: Light"));
}

const gchar *
appearance_mode_to_icon_name (AppearanceMode mode)
{
  return mode == APPEARANCE_MODE_DARK
         ? "weather-clear-night"
         : "weather-clear";
}
