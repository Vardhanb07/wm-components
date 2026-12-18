project(
  'wifi_manager',
  'cpp',
  version: '1.0',
  license: 'MIT',
  default_options: ['cpp_std=c++17'],
)

gtk = [dependency('gtkmm-4.0')]

gnome = import('gnome')

app_resources = gnome.compile_resources(
  'wifi-manager-resources',
  'resources.gresource.xml',
  source_dir: '.',
  c_name: 'wifi_manager',
)

executable(
  'vwifimanager',
  'main.cc',
  app_resources,
  dependencies: [gtk],
  install: true,
)
