#include <xfconf/xfconf.h>

#include "xfconf-backend.h"

#define XSETTINGS_CHANNEL "xsettings"
#define XSETTINGS_GTK_THEME "/Net/ThemeName"
#define XSETTINGS_ICON_THEME "/Net/IconThemeName"
#define XFWM4_CHANNEL "xfwm4"
#define XFWM4_THEME "/general/theme"

static guint backend_refcount;

static GQuark
appearance_backend_error_quark (void)
{
  return g_quark_from_static_string ("appearance-backend-error");
}

static gchar *
xfce_get_string (const gchar *channel_name,
                 const gchar *property_name)
{
  XfconfChannel *channel;

  channel = xfconf_channel_get (channel_name);

  return xfconf_channel_get_string (channel, property_name, NULL);
}

static gboolean
xfce_set_string (const gchar *channel_name,
                 const gchar *property_name,
                 const gchar *value,
                 GError      **error)
{
  XfconfChannel *channel;

  channel = xfconf_channel_get (channel_name);
  if (G_UNLIKELY (channel == NULL))
    {
      g_set_error (error,
                   appearance_backend_error_quark (),
                   1,
                   "Unable to open xfconf channel '%s'",
                   channel_name);
      return FALSE;
    }

  if (xfconf_channel_set_string (channel, property_name, value))
    return TRUE;

  g_set_error (error,
               appearance_backend_error_quark (),
               2,
               "Unable to set xfconf property '%s' on channel '%s'",
               property_name,
               channel_name);
  return FALSE;
}

gboolean
appearance_xfconf_backend_init (GError **error)
{
  if (backend_refcount++ > 0)
    return TRUE;

  if (xfconf_init (error))
    return TRUE;

  backend_refcount = 0;
  return FALSE;
}

void
appearance_xfconf_backend_shutdown (void)
{
  if (backend_refcount == 0)
    return;

  backend_refcount--;
  if (backend_refcount == 0)
    xfconf_shutdown ();
}

gchar *
xfce_get_gtk_theme (void)
{
  return xfce_get_string (XSETTINGS_CHANNEL, XSETTINGS_GTK_THEME);
}

gchar *
xfce_get_icon_theme (void)
{
  return xfce_get_string (XSETTINGS_CHANNEL, XSETTINGS_ICON_THEME);
}

gchar *
xfce_get_wm_theme (void)
{
  return xfce_get_string (XFWM4_CHANNEL, XFWM4_THEME);
}

gboolean
xfce_set_gtk_theme (const gchar *theme,
                    GError      **error)
{
  return xfce_set_string (XSETTINGS_CHANNEL, XSETTINGS_GTK_THEME, theme, error);
}

gboolean
xfce_set_icon_theme (const gchar *theme,
                     GError      **error)
{
  return xfce_set_string (XSETTINGS_CHANNEL, XSETTINGS_ICON_THEME, theme, error);
}

gboolean
xfce_set_wm_theme (const gchar *theme,
                   GError      **error)
{
  return xfce_set_string (XFWM4_CHANNEL, XFWM4_THEME, theme, error);
}
