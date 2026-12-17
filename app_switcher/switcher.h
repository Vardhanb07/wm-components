#pragma once

#include "enums.h"
#include "gtkmm/box.h"
#include "gtkmm/window.h"
#include "ipc.h"

#include <vector>

class Switcher : public Gtk::Window {
public:
  Switcher(Compositor compositor);
  virtual ~Switcher();

protected:


  Gtk::Box hBox;

  std::shared_ptr<Ipc> ipc;
  std::vector<Client> clients;
};
