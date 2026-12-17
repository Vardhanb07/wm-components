#include "enums.h"
#include "gtkmm/application.h"
#include "switcher.h"

#include <cstdlib>
#include <iostream>
#include <string>

static std::string getEnv(const char *key) {
  const char *val = std::getenv(key);
  if (!val) {
    return "";
  }
  return val;
}

int main(void) {
  std::string compositor = getEnv("XDG_CURRENT_DESKTOP");
  if (compositor.empty()) {
    compositor = getEnv("XDG_SESSION_DESKTOP");
  }
  Compositor currentCompositor = Compositor::NONE;
  if (compositor == "NIRI" || compositor == "niri") {
    currentCompositor = Compositor::NIRI;
  } else if (compositor == "SWAY" || compositor == "sway") {
    currentCompositor = Compositor::SWAY;
  } else if (compositor == "MANGO" || compositor == "mango") {
    currentCompositor = Compositor::MANGO;
  }

  if (currentCompositor == Compositor::NONE) {
    std::cerr << "unsupported compositor" << std::endl;
    return EXIT_FAILURE;
  }

  auto app =
      Gtk::Application::create("com.vardhanbattula.wm-components.app_switcher");
  return app->make_window_and_run<Switcher>(0, nullptr, currentCompositor);
}
