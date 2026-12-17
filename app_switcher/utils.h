#pragma once

#include "giomm/icon.h"
#include "glibmm/refptr.h"

Glib::RefPtr<Gio::Icon> getIcon(const std::string &appId);
