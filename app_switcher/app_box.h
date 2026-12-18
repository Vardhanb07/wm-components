#pragma once

#include "gtkmm/box.h"
#include "ipc.h"

#include <memory>

class AppBox : public Gtk::Box {
public:
  AppBox(Client client, std::shared_ptr<Ipc> ipc);
  virtual ~AppBox();
protected:
  bool on_key_pressed_handler(unsigned int, unsigned int, Gdk::ModifierType);
  void on_click_handler(int, double, double);
  void close_root_window();

  std::shared_ptr<Ipc> ipc;
  Client client;
};
