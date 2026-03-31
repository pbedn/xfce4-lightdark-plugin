#ifndef __APPEARANCE_H__
#define __APPEARANCE_H__

#include <glib.h>

G_BEGIN_DECLS

typedef enum
{
  APPEARANCE_MODE_LIGHT,
  APPEARANCE_MODE_DARK,
} AppearanceMode;

typedef struct
{
  gchar *gtk_theme;
  gchar *icon_theme;
  gchar *wm_theme;
} AppearanceProfile;

typedef struct
{
  AppearanceProfile light;
  AppearanceProfile dark;
} AppearanceConfig;

void appearance_config_init_defaults (AppearanceConfig *config);
void appearance_config_clear (AppearanceConfig *config);

AppearanceMode appearance_detect_current (const AppearanceConfig *config);
AppearanceMode appearance_next (AppearanceMode current);
gboolean appearance_apply (const AppearanceConfig *config,
                           AppearanceMode         mode,
                           GError        **error);
gchar *appearance_mode_to_tooltip (AppearanceMode mode);
const gchar *appearance_mode_to_icon_name (AppearanceMode mode);

G_END_DECLS

#endif /* !__APPEARANCE_H__ */
