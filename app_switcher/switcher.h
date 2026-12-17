#pragma once

#include "enums.h"
#include "gtkmm/window.h"

class Switcher : public Gtk::Window {
public:
  Switcher(Compositor compositor);
  virtual ~Switcher();

protected:


  Compositor compositor;
};
