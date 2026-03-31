# xfce4-lightdark-plugin

`xfce4-lightdark-plugin` is a small Xfce panel plugin that toggles between light and dark appearance profiles by reading and writing Xfce settings through `xfconf`.

Current scope:

- Single panel button with tooltip and state icon
- Toggle between configurable light and dark profiles
- Native Xfce settings integration for GTK theme, icon theme, and xfwm theme
- Plugin preferences dialog for profile names

The project is intentionally small. It is meant to be understandable, easy to debug, and a reasonable starting point for a future upstream-quality Xfce plugin.

## Build

Dependencies:

- `gtk+-3.0`
- `glib-2.0`
- `libxfce4panel-2.0`
- `libxfce4ui-2`
- `libxfce4util-1.0`
- `libxfconf-0`
- `meson`
- `ninja`

Build and install:

```bash
meson setup build --prefix=/usr
meson compile -C build
meson install -C build
xfce4-panel -r
```

The `--prefix=/usr` part matters for local testing on Debian-like systems. Installing under `/usr/local` may leave the plugin undiscoverable in the Xfce panel item list.

Expected install locations:

```text
/usr/lib/x86_64-linux-gnu/xfce4/panel/plugins/liblightdark.so
/usr/share/xfce4/panel/plugins/lightdark.desktop
```

## Usage

After installation:

1. Open the Xfce panel preferences.
2. Add `Light/Dark Toggle` to the panel.
3. Click the plugin to switch between the configured light and dark profiles.
4. Open the plugin properties dialog to change the GTK, icon, and xfwm theme names used by each profile.

Detection is currently based on the active GTK theme. If the configured dark GTK theme matches `/Net/ThemeName`, the plugin reports `Dark`; otherwise it reports `Light`.

## Roadmap

- Validate configured theme names before applying them
- Optional custom plugin icon instead of the generic theme icon
- Optional warm-color backend for a third `Dark + Warm` mode
- Cleaner release packaging and CI for public hosting

## Publishing Notes

Before proposing the project upstream, it still needs:

- A stable public repository URL
- Real issue tracker / homepage metadata in `meson.build`
- A custom icon and screenshots
- Broader testing across Xfce versions and distributions
