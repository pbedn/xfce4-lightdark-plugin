#!/usr/bin/env bash
set -euo pipefail

if [[ ${EUID} -ne 0 ]]; then
  echo "Run this script with sudo:"
  echo "  sudo $0"
  exit 1
fi

target_user=${SUDO_USER:-${USER}}
target_home=$(getent passwd "${target_user}" | cut -d: -f6)

if [[ -z "${target_home}" ]]; then
  echo "Unable to determine the home directory for ${target_user}."
  exit 1
fi

remove_if_exists() {
  local path=$1

  if [[ -e "$path" || -L "$path" ]]; then
    rm -rf -- "$path"
    printf 'removed %s\n' "$path"
  fi
}

remove_glob() {
  local pattern=$1
  local matched=0
  shopt -s nullglob

  for path in $pattern; do
    matched=1
    rm -rf -- "$path"
    printf 'removed %s\n' "$path"
  done

  shopt -u nullglob

  if [[ $matched -eq 0 ]]; then
    printf 'no match %s\n' "$pattern"
  fi
}

echo "Cleaning old plugin traces..."

# Old xfce4-sample-plugin installs.
remove_if_exists /usr/share/xfce4/panel/plugins/sample.desktop
remove_if_exists /usr/lib/x86_64-linux-gnu/xfce4/panel/plugins/libsample.so
remove_if_exists /usr/share/icons/hicolor/scalable/apps/xfce4-sample-plugin.svg
remove_if_exists /usr/share/icons/hicolor/48x48/apps/xfce4-sample-plugin.png
remove_glob "/usr/share/locale/*/LC_MESSAGES/xfce4-sample-plugin.mo"
remove_if_exists /usr/local/share/xfce4/panel/plugins/sample.desktop
remove_if_exists /usr/local/lib/x86_64-linux-gnu/xfce4/panel/plugins/libsample.so
remove_if_exists /usr/local/share/icons/hicolor/scalable/apps/xfce4-sample-plugin.svg
remove_if_exists /usr/local/share/icons/hicolor/48x48/apps/xfce4-sample-plugin.png
remove_glob "/usr/local/share/locale/*/LC_MESSAGES/xfce4-sample-plugin.mo"

# Old appearance-toggle installs.
remove_if_exists /usr/share/xfce4/panel/plugins/appearance-toggle.desktop
remove_if_exists /usr/lib/x86_64-linux-gnu/xfce4/panel/plugins/libappearance-toggle.so
remove_if_exists /usr/share/icons/hicolor/scalable/apps/appearance-toggle.svg
remove_if_exists /usr/share/icons/hicolor/48x48/apps/appearance-toggle.png
remove_glob "/usr/share/locale/*/LC_MESSAGES/appearance-toggle.mo"
remove_if_exists /usr/local/share/xfce4/panel/plugins/appearance-toggle.desktop
remove_if_exists /usr/local/lib/x86_64-linux-gnu/xfce4/panel/plugins/libappearance-toggle.so
remove_if_exists /usr/local/share/icons/hicolor/scalable/apps/appearance-toggle.svg
remove_if_exists /usr/local/share/icons/hicolor/48x48/apps/appearance-toggle.png
remove_glob "/usr/local/share/locale/*/LC_MESSAGES/appearance-toggle.mo"

# Local leftover source checkouts.
remove_if_exists "${target_home}/xfce/xfce4-sample-plugin"
remove_if_exists "${target_home}/xfce/appearance-toggle"
remove_if_exists "${target_home}/xfce/xfce4-appearance-toggle-plugin"

echo "Cleanup finished."
