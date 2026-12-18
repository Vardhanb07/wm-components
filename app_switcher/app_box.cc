#include "app_box.h"
#include "gdk/gdkkeysyms.h"
#include "glib.h"
#include "gtkmm/enums.h"
#include "gtkmm/eventcontrollerkey.h"
#include "gtkmm/gestureclick.h"
#include "gtkmm/image.h"
#include "gtkmm/object.h"
#include "gtkmm/window.h"
#include "ipc.h"
#include "sigc++/functors/mem_fun.h"
#include "utils.h"

#include <dirent.h>
#include <memory>

AppBox::AppBox(Client client, std::shared_ptr<Ipc> ipc)
    : ipc(ipc), client(client) {
  set_orientation(Gtk::Orientation::VERTICAL);
  set_focusable(true);
  auto *img = Gtk::make_managed<Gtk::Image>();
  img->set(getIcon(client.appId));
  img->set_pixel_size(60);
  append(*img);

  auto clickController = Gtk::GestureClick::create();
  clickController->signal_pressed().connect(
      sigc::mem_fun(*this, &AppBox::on_click_handler));
  add_controller(clickController);

  auto keyController = Gtk::EventControllerKey::create();
  keyController->signal_key_pressed().connect(
      sigc::mem_fun(*this, &AppBox::on_key_pressed_handler), false);
  add_controller(keyController);

  add_css_class("app-box");
}

AppBox::~AppBox() {}

void AppBox::on_click_handler(int, double, double) {
  ipc->activateClient(client.id);
  close_root_window();
}

auto AppBox::on_key_pressed_handler(guint keyval, guint,
                                    Gdk::ModifierType state) -> bool {
  if (keyval == GDK_KEY_Return) {
    ipc->activateClient(client.id);
    close_root_window();
    return true;
  }
  return false;
}

void AppBox::close_root_window() {
  if (auto *window = dynamic_cast<Gtk::Window *>(get_root())) {
    window->close();
  }
}
