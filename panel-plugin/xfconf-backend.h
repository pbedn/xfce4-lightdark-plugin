#ifndef __XFCONF_BACKEND_H__
#define __XFCONF_BACKEND_H__

#include <glib.h>

G_BEGIN_DECLS

gboolean appearance_xfconf_backend_init (GError **error);
void appearance_xfconf_backend_shutdown (void);

gchar *xfce_get_gtk_theme (void);
gchar *xfce_get_icon_theme (void);
gchar *xfce_get_wm_theme (void);

gboolean xfce_set_gtk_theme (const gchar *theme,
                             GError      **error);
gboolean xfce_set_icon_theme (const gchar *theme,
                              GError      **error);
gboolean xfce_set_wm_theme (const gchar *theme,
                            GError      **error);

G_END_DECLS

#endif /* !__XFCONF_BACKEND_H__ */
