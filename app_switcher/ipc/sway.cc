#include "sway.h"
#include "ipc.h"

#include <glibmm/spawn.h>
#include <iostream>
#include <nlohmann/json.hpp>
#include <ostream>
#include <string>
#include <vector>

using nlohmann::json;

static void collectSwayClients(const json &node, std::vector<Client> &clients) {
  if (node.contains("pid") && !node["pid"].is_null()) {
    std::string appId;
    if (node.contains("app_id") && node["app_id"].is_string()) {
      appId = node["app_id"].get<std::string>();
    } else if (node.contains("window_properties") &&
               node["window_properties"].contains("class") &&
               node["window_properties"]["class"].is_string()) {
      appId = node["window_properties"]["class"].get<std::string>();
    }

    clients.push_back(Client{
        .appId = std::move(appId),
        .title = node.contains("name") && node["name"].is_string()
                     ? node["name"].get<std::string>()
                     : "",
        .id = node.value("id", 0),
        .isFocused = node.value("focused", false),
    });
  }

  for (const char *key : {"nodes", "floating_nodes"}) {
    if (node.contains(key) && node[key].is_array()) {
      for (const auto &child : node[key]) {
        collectSwayClients(child, clients);
      }
    }
  }
}

auto SwayIpc::getAllClients() -> std::vector<Client> {
  std::string stdout;
  std::string stderr;
  int exit_code = 0;
  Glib::spawn_command_line_sync("swaymsg -rt get_tree", &stdout, &stderr,
                                &exit_code);
  if (!stderr.empty()) {
    std::cerr << "vappswitcher: " << stderr << std::endl;
    return {};
  }
  json tree = json::parse(stdout);
  std::vector<Client> clients;
  collectSwayClients(tree, clients);
  return clients;
}

void SwayIpc::activateClient(int clientId) {
  std::string stdout;
  std::string stderr;
  int exit_code = 0;
  std::string cmd =
      "swaymsg '[conn_id=" + std::to_string(clientId) + "] focus'";
  Glib::spawn_command_line_sync(cmd, &stdout, &stderr, &exit_code);
  if (!stderr.empty()) {
    std::cerr << "vappswitcher: " << stderr << std::endl;
  }
}
