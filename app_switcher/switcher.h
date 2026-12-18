#pragma once

#include "app_box.h"
#include "enums.h"
#include "glib.h"
#include "gtkmm/box.h"
#include "gtkmm/window.h"
#include "ipc.h"
#include "gtkmm/label.h"

#include <vector>

class Switcher : public Gtk::Window {
public:
  Switcher(Compositor compositor);
  virtual ~Switcher();

protected:
  gboolean on_key_press(guint, guint, Gdk::ModifierType);
  void sync_selected_client_with_label(int);

  Gtk::Box hBox;
  Gtk::Box vBox;
  Gtk::Label label;
  std::shared_ptr<Ipc> ipc;
  std::vector<Client> clients;
  std::vector<AppBox*> appBoxes;
  int selected_client_idx;
};
