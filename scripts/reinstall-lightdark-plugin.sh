#!/usr/bin/env bash
set -euo pipefail

# SCRIPT_DIR=$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)
REPO_DIR=$(cd "${SCRIPT_DIR}/.." && pwd)
# CLEANUP_SCRIPT="${SCRIPT_DIR}/cleanup-old-plugin-traces.sh"

if [[ ${EUID} -ne 0 ]]; then
  echo "Run this script with sudo:"
  echo "  sudo $0"
  exit 1
fi

# if [[ ! -x "${CLEANUP_SCRIPT}" ]]; then
#   echo "Missing cleanup script: ${CLEANUP_SCRIPT}"
#   exit 1
# fi

# echo "Cleaning old plugin traces..."
# "${CLEANUP_SCRIPT}"

echo "Rebuilding xfce4-lightdark-plugin..."
rm -rf "${REPO_DIR}/build"
meson setup "${REPO_DIR}/build" "${REPO_DIR}" --prefix=/usr
meson compile -C "${REPO_DIR}/build"

echo "Installing xfce4-lightdark-plugin..."
meson install -C "${REPO_DIR}/build"

echo "Restarting xfce4-panel..."
if command -v xfce4-panel >/dev/null 2>&1; then
  xfce4-panel -r || true
else
  echo "xfce4-panel not found in PATH, skipping panel restart."
fi

echo "Done."
