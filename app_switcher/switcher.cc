#include "switcher.h"
#include "app_box.h"
#include "enums.h"
#include "gdk/gdkkeysyms.h"
#include "gdkmm/display.h"
#include "gdkmm/enums.h"
#include "glib.h"
#include "gtk/gtk.h"
#include "gtk4-layer-shell.h"
#include "gtkmm/cssprovider.h"
#include "gtkmm/enums.h"
#include "gtkmm/eventcontroller.h"
#include "gtkmm/eventcontrollerkey.h"
#include "gtkmm/eventcontrollermotion.h"
#include "gtkmm/object.h"
#include "gtkmm/stylecontext.h"
#include "ipc.h"
#include "pangomm/layout.h"
#include "sigc++/functors/mem_fun.h"

#include <unistd.h>
#include <vector>

Switcher::Switcher(Compositor compositor)
    : hBox(Gtk::Orientation::HORIZONTAL, 8),
      vBox(Gtk::Orientation::VERTICAL, 8), ipc(createIpc(compositor)) {

  gtk_layer_init_for_window(gobj());
  gtk_layer_set_layer(gobj(), GTK_LAYER_SHELL_LAYER_TOP);
  gtk_layer_set_keyboard_mode(gobj(), GTK_LAYER_SHELL_KEYBOARD_MODE_EXCLUSIVE);
  gtk_layer_auto_exclusive_zone_enable(gobj());

  set_resizable(false);

  clients = ipc->getAllClients();

  if (clients.empty()) {
    close();
    return;
  }

  label.set_wrap(true);
  label.set_wrap_mode(Pango::WrapMode::WORD_CHAR);
  label.set_max_width_chars(1);
  label.set_justify(Gtk::Justification::CENTER);
  label.set_xalign(0.5f);
  label.add_css_class("client-title");

  for (int i = 0; i < clients.size(); i++) {
    if (clients[i].isFocused) {
      selected_client_idx = i;
    }
    auto *appBox = Gtk::make_managed<AppBox>(clients[i], ipc);
    auto motionController = Gtk::EventControllerMotion::create();
    motionController->signal_enter().connect(
        [this, i](double, double) { sync_selected_client_with_label(i); });
    appBox->add_controller(motionController);
    hBox.append(*appBox);
    appBoxes.push_back(appBox);
  }
  hBox.set_halign(Gtk::Align::CENTER);
  hBox.set_valign(Gtk::Align::CENTER);
  vBox.append(hBox);
  vBox.append(label);
  vBox.add_css_class("switcher");

  set_child(vBox);

  auto keyController = Gtk::EventControllerKey::create();
  keyController->set_propagation_phase(Gtk::PropagationPhase::CAPTURE);
  keyController->signal_key_pressed().connect(
      sigc::mem_fun(*this, &Switcher::on_key_press), false);
  add_controller(keyController);
  sync_selected_client_with_label(selected_client_idx);

  auto cssProvider = Gtk::CssProvider::create();
  cssProvider->load_from_resource(
      "/com/vardhanbattula/wm-components/app_switcher/styles.css");
  Gtk::StyleContext::add_provider_for_display(
      Gdk::Display::get_default(), cssProvider,
      GTK_STYLE_PROVIDER_PRIORITY_APPLICATION);
}

Switcher::~Switcher() {}

auto Switcher::on_key_press(guint keyval, guint, Gdk::ModifierType state)
    -> gboolean {
  if (keyval == GDK_KEY_Escape) {
    close();
    return true;
  }
  if (keyval == GDK_KEY_Right) {
    sync_selected_client_with_label(selected_client_idx + 1);
    return true;
  }
  if (keyval == GDK_KEY_Left) {
    sync_selected_client_with_label(selected_client_idx - 1);
    return true;
  }
  return false;
}

void Switcher::sync_selected_client_with_label(int idx) {
  for (auto const &appBox : appBoxes) {
    appBox->remove_css_class("selected");
  }
  int size = clients.size();
  selected_client_idx = ((idx % size) + size) % size;
  appBoxes[selected_client_idx]->add_css_class("selected");
  set_focus(*appBoxes[selected_client_idx]);
  label.set_label(clients[selected_client_idx].title);
}
