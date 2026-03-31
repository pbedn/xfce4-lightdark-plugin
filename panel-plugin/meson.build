plugin_sources = [
  'appearance.c',
  'appearance.h',
  'plugin.c',
  'xfconf-backend.c',
  'xfconf-backend.h',
  xfce_revision_h,
]

plugin_install_subdir = 'xfce4' / 'panel' / 'plugins'

plugin_lib = shared_module(
  'lightdark',
  plugin_sources,
  gnu_symbol_visibility: 'hidden',
  include_directories: [
    include_directories('..'),
  ],
  dependencies: [
    glib,
    gtk,
    libxfce4panel,
    libxfce4ui,
    libxfce4util,
    dependency('libxfconf-0', version: dependency_versions['xfce4']),
  ],
  install: true,
  install_dir: get_option('prefix') / get_option('libdir') / plugin_install_subdir,
)

i18n.merge_file(
  input: 'lightdark.desktop.in',
  output: 'lightdark.desktop',
  po_dir: '..' / 'po',
  type: 'desktop',
  install: true,
  install_dir: get_option('prefix') / get_option('datadir') / plugin_install_subdir,
)
