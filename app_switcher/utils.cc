#include "giomm/appinfo.h"
#include "giomm/desktopappinfo.h"
#include "giomm/icon.h"
#include "giomm/themedicon.h"
#include "glibmm/refptr.h"

#include <algorithm>
#include <cctype>
#include <memory>
#include <string>

static std::string toLower(std::string s) {
  std::transform(s.begin(), s.end(), s.begin(), [](unsigned char c) {
    return static_cast<char>(std::tolower(c));
  });
  return s;
}

static bool endsWith(std::string str, std::string suffix) {
  return str.size() >= suffix.size() &&
         str.compare(str.size() - suffix.size(), suffix.size(), suffix) == 0;
}

Glib::RefPtr<Gio::Icon> getIcon(const std::string &appId) {
  if (appId.empty()) {
    return Gio::ThemedIcon::create("application-x-executable");
  }
  if (auto info = Gio::DesktopAppInfo::create(appId + ".desktop")) {
    if (auto icon = info->get_icon())
      return icon;
  }

  const std::string target = toLower(appId);
  for (const auto &app : Gio::AppInfo::get_all()) {
    auto desktop = std::dynamic_pointer_cast<Gio::DesktopAppInfo>(app);
    if (!desktop)
      continue;
    std::string id = toLower(desktop->get_id());
    if (endsWith(id, ".desktop"))
      id.erase(id.size() - 8);
    std::string wmClass = toLower(desktop->get_startup_wm_class());
    std::string exec = toLower(desktop->get_executable());
    if (id == target || wmClass == target || exec == target ||
        endsWith(id, "." + target)) {
      if (auto icon = desktop->get_icon())
        return icon;
    }
  }
  return Gio::ThemedIcon::create({appId, "application-x-executable"});
}
