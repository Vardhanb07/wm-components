project(
  'app_switcher',
  'cpp',
  version: '1.0',
  license: 'MIT',
  default_options: ['cpp_std=c++17'],
)

gtk = [dependency('gtkmm-4.0'), dependency('gtk4-layer-shell-0')]

inc = include_directories('.', 'ipc', 'vendor/json/include')

sources = files(
  'ipc/ipc.cc',
  'ipc/mango.cc',
  'ipc/niri.cc',
  'ipc/sway.cc',
  'app_box.cc',
  'main.cc',
  'switcher.cc',
  'utils.cc',
)

gnome = import('gnome')

app_resources = gnome.compile_resources(
  'app-switcher-resources',
  'resources.gresource.xml',
  source_dir: '.',
  c_name: 'app_switcher',
)

executable(
  'vappswitcher',
  sources,
  app_resources,
  include_directories: inc,
  dependencies: [gtk],
  install: true,
)
